#include "RemoteTransfer.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {

bool
ContainsLineBreak(const std::string& value) {
	return value.find('\n') != std::string::npos
		|| value.find('\r') != std::string::npos;
}
//---------------------------------------------------------------------------------------------------------------------------------//


int
RunSftp(const RemoteLocation& remote, const std::string& command,
	std::string& errorDetails) {
	char batchPath[] = "/tmp/Globe-sftp-XXXXXX";
	int batchFile = mkstemp(batchPath);
	if (batchFile < 0)
		return errno;

	ssize_t expected = static_cast<ssize_t>(command.size());
	ssize_t written = write(batchFile, command.data(), command.size());
	close(batchFile);
	if (written != expected) {
		int error = written < 0 ? errno : EIO;
		unlink(batchPath);
		return error;
	}

	int passwordPipe[2];
	if (pipe(passwordPipe) != 0) {
		int error = errno;
		unlink(batchPath);
		return error;
	}
	int outputPipe[2];
	if (pipe(outputPipe) != 0) {
		int error = errno;
		close(passwordPipe[0]);
		close(passwordPipe[1]);
		unlink(batchPath);
		return error;
	}

	pid_t child = fork();
	if (child < 0) {
		int error = errno;
		close(passwordPipe[0]);
		close(passwordPipe[1]);
		close(outputPipe[0]);
		close(outputPipe[1]);
		unlink(batchPath);
		return error;
	}

	if (child == 0) {
		close(passwordPipe[1]);
		close(outputPipe[0]);
		if (passwordPipe[0] != 3) {
			dup2(passwordPipe[0], 3);
			close(passwordPipe[0]);
		}
		dup2(outputPipe[1], STDOUT_FILENO);
		dup2(outputPipe[1], STDERR_FILENO);
		close(outputPipe[1]);

		std::string destination = remote.username + "@" + remote.server;
		execlp("sshpass", "sshpass", "-d", "3", "sftp",
			"-oBatchMode=no", "-oStrictHostKeyChecking=accept-new",
			"-oConnectTimeout=15", "-b", batchPath,
			destination.c_str(), static_cast<char*>(nullptr));
		_exit(127);
	}

	close(passwordPipe[0]);
	close(outputPipe[1]);
	std::string password = remote.password + "\n";
	(void)write(passwordPipe[1], password.data(), password.size());
	close(passwordPipe[1]);

	char buffer[1024];
	ssize_t bytesRead = 0;
	while ((bytesRead = read(outputPipe[0], buffer, sizeof(buffer))) > 0)
		errorDetails.append(buffer, static_cast<std::size_t>(bytesRead));
	close(outputPipe[0]);

	int status = 0;
	pid_t waited = 0;
	do {
		waited = waitpid(child, &status, 0);
	} while (waited < 0 && errno == EINTR);
	unlink(batchPath);
	if (waited < 0)
		return errno;
	if (!WIFEXITED(status))
		return EIO;
	if (WEXITSTATUS(status) == 0)
		return 0;
	if (WEXITSTATUS(status) == 127)
		return ENOENT;
	return EIO;
}
//---------------------------------------------------------------------------------------------------------------------------------//

} // namespace


bool
IsValidRemoteLocation(const RemoteLocation& remote) {
	return !remote.username.empty() && !remote.server.empty()
		&& !remote.filename.empty() && !ContainsLineBreak(remote.username)
		&& !ContainsLineBreak(remote.password)
		&& !ContainsLineBreak(remote.server)
		&& !ContainsLineBreak(remote.location)
		&& !ContainsLineBreak(remote.filename)
		&& remote.username.front() != '-' && remote.server.front() != '-'
		&& remote.filename != "." && remote.filename != ".."
		&& remote.filename.find('/') == std::string::npos;
}
//---------------------------------------------------------------------------------------------------------------------------------//


std::string
RemotePath(const RemoteLocation& remote) {
	if (remote.location.empty() || remote.location == ".")
		return remote.filename;
	if (remote.location.back() == '/')
		return remote.location + remote.filename;
	return remote.location + "/" + remote.filename;
}
//---------------------------------------------------------------------------------------------------------------------------------//


std::string
QuoteSftpPath(const std::string& path) {
	std::string quoted("\"");
	for (char character : path) {
		if (character == '\\' || character == '"')
			quoted += '\\';
		quoted += character;
	}
	quoted += '"';
	return quoted;
}
//---------------------------------------------------------------------------------------------------------------------------------//


int
DownloadRemoteFile(const RemoteLocation& remote,
	const std::string& localPath, std::string& errorDetails) {
	if (!IsValidRemoteLocation(remote))
		return EINVAL;
	std::string command = "get " + QuoteSftpPath(RemotePath(remote)) + " "
		+ QuoteSftpPath(localPath) + "\n";
	return RunSftp(remote, command, errorDetails);
}
//---------------------------------------------------------------------------------------------------------------------------------//


int
UploadRemoteFile(const RemoteLocation& remote,
	const std::string& localPath, std::string& errorDetails) {
	if (!IsValidRemoteLocation(remote))
		return EINVAL;
	std::string command = "put " + QuoteSftpPath(localPath) + " "
		+ QuoteSftpPath(RemotePath(remote)) + "\n";
	return RunSftp(remote, command, errorDetails);
}
//---------------------------------------------------------------------------------------------------------------------------------//
