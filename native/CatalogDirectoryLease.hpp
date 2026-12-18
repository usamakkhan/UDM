#pragma once
#include "Core.hpp"
namespace udm {
// A kernel file-sharing lease is independent of Windows session and instance
// tags. Keep this zero-growth owner file: deleting it is not a release protocol.
class CatalogDirectoryLease {
 friend class RecoveryDataLease;
 Handle directory,file;
public:
 explicit CatalogDirectoryLease(const fs::path& root){
  if(!root.is_absolute())throw std::runtime_error("The UDM data folder must be absolute.");
  fs::create_directories(root);
  directory.h=CreateFileW(root.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  BY_HANDLE_FILE_INFORMATION info{};
  if(!directory||!GetFileInformationByHandle(directory.h,&info)||(info.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT)||!(info.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY))throw std::runtime_error("Cannot protect the UDM data folder. Original preserved.");
  const auto path=root/L".udm-data-owner.lock";
  file.h=CreateFileW(path.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_HIDDEN|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(!file){const auto error=GetLastError();if(error==ERROR_SHARING_VIOLATION||error==ERROR_LOCK_VIOLATION)throw std::runtime_error("This UDM data folder is already open in another process or Windows session. Close that instance first.");throw std::runtime_error("Cannot acquire the UDM data-folder lease (Windows error "+std::to_string(error)+"). Original preserved.");}
  if(!GetFileInformationByHandle(file.h,&info)||(info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))||info.nNumberOfLinks!=1)throw std::runtime_error("The UDM data-folder lease is not an ordinary private file. Original preserved.");
 }
 CatalogDirectoryLease(const CatalogDirectoryLease&)=delete;
 CatalogDirectoryLease& operator=(const CatalogDirectoryLease&)=delete;
};
}
