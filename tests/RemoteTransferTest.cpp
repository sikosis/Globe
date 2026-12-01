#include "RemoteTransfer.h"

#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

void
Expect(bool condition, const char* message) {
	if (!condition) {
		std::cerr << message << '\n';
		std::exit(1);
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//

} // namespace


int
main() {
	RemoteLocation remote { "alice", "secret", "example.test",
		"/srv/web site", "index.html" };
	Expect(IsValidRemoteLocation(remote), "A complete remote location is valid");
	Expect(RemotePath(remote) == "/srv/web site/index.html",
		"Remote location and filename are joined");
	Expect(QuoteSftpPath("a \\\"file\"") == "\"a \\\\\\\"file\\\"\"",
		"SFTP paths are safely quoted");

	remote.location = "/srv/";
	Expect(RemotePath(remote) == "/srv/index.html",
		"A trailing slash is not duplicated");
	remote.filename = "bad\nput /tmp/file";
	Expect(!IsValidRemoteLocation(remote), "SFTP command injection is rejected");
	remote.filename = "nested/index.html";
	Expect(!IsValidRemoteLocation(remote),
		"The filename cannot escape the local working directory");
	std::string errorDetails;
	Expect(DownloadRemoteFile(remote, "/tmp/not-used", errorDetails) == EINVAL,
		"Invalid remote input is rejected before starting SFTP");

	std::cout << "Remote transfer tests passed\n";
	return 0;
}
//---------------------------------------------------------------------------------------------------------------------------------//
