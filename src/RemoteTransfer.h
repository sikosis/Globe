#ifndef GLOBE_REMOTE_TRANSFER_H
#define GLOBE_REMOTE_TRANSFER_H

#include <string>

struct RemoteLocation {
	std::string username;
	std::string password;
	std::string server;
	std::string location;
	std::string filename;
};

bool IsValidRemoteLocation(const RemoteLocation& remote);
std::string RemotePath(const RemoteLocation& remote);
std::string QuoteSftpPath(const std::string& path);
int DownloadRemoteFile(const RemoteLocation& remote,
	const std::string& localPath, std::string& errorDetails);
int UploadRemoteFile(const RemoteLocation& remote,
	const std::string& localPath, std::string& errorDetails);

#endif
