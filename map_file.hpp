#pragma once

#include <cassert>
#include <filesystem>
#include <vector>

#ifdef WIN32
#include <Windows.h>
//#include <win32_helper.hpp>
#endif
#ifdef __unix__
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#endif

namespace map_file {

#ifdef _WIN32
//using namespace win32_helper;
class file_mapping {
public:
  file_mapping(std::filesystem::path path) :
	hFile{create_file(path, GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING)}
  {
    hMapping.reset(CreateFileMapping(hFile.get(), NULL, PAGE_READONLY, 0, 0, NULL));
    mmaped_ptr = MapViewOfFile(hMapping.get(), FILE_MAP_READ, 0, 0, 0);
    m_size = GetFileSize(hFile.get(), NULL);
  }
  file_mapping(const file_mapping &file) = delete;
  file_mapping(file_mapping &&file) 
 :  mmaped_ptr{file.mmaped_ptr},
	hMapping{std::move(file.hMapping)},
	hFile{std::move(file.hFile)}
  {
	file.mmaped_ptr = nullptr;
  }
  ~file_mapping() {
	if (mmaped_ptr != nullptr) {
		UnmapViewOfFile(mmaped_ptr);
		mmaped_ptr = nullptr;
	}
  }
  file_mapping &operator=(const file_mapping &file) = delete;
  file_mapping &operator=(file_mapping &&file) {
	mmaped_ptr = file.mmaped_ptr;
	hMapping = std::move(file.hMapping);
	hFile = std::move(file.hFile);

	file.mmaped_ptr = nullptr;
  }

  auto data() const {
    return static_cast<const uint8_t *>(mmaped_ptr);
  }
  auto data() {
    return static_cast<uint8_t *>(mmaped_ptr);
  }
  // file size
  size_t size() const { return m_size; }

private:
  handle hFile;
  handle hMapping;
  void *mmaped_ptr;
  size_t m_size; // count of byte
};
#else
class file_mapping {
public:
  file_mapping(std::filesystem::path path) {
    m_file_descriptor = open(path.c_str(), O_RDONLY);
    m_size = lseek(m_file_descriptor, 0, SEEK_END);
    mmaped_ptr =
        mmap(NULL, m_size, PROT_READ, MAP_PRIVATE, m_file_descriptor, 0);
  }
  file_mapping(const file_mapping &file) = delete;
  file_mapping(file_mapping &&file)
      :
      m_file_descriptor{file.m_file_descriptor},
      m_size{file.m_size},
      mmaped_ptr{file.mmaped_ptr}
      {
          file.m_file_descriptor = -1;
          file.m_size = 0;
          file.mmaped_ptr = nullptr;
  }
  ~file_mapping() {
    if (mmaped_ptr != nullptr) {
        munmap(mmaped_ptr, m_size);
    }
    if (m_file_descriptor != -1) {
        close(m_file_descriptor);
    }
  }
  file_mapping &operator=(const file_mapping &file) = delete;
  file_mapping &operator=(file_mapping &&file) {
      m_file_descriptor = file.m_file_descriptor;
      m_size = file.m_size;
      mmaped_ptr = file.mmaped_ptr;
      file.m_file_descriptor = -1;
      file.m_size = 0;
      file.mmaped_ptr = nullptr;
      return *this;
  }

  const uint32_t *data() const {
    return static_cast<const uint32_t *>(mmaped_ptr);
  }
  uint32_t *data() {
    return static_cast<uint32_t *>(mmaped_ptr);
  }
  size_t size() const { return m_size; }

private:
  int m_file_descriptor;
  void *mmaped_ptr;
  size_t m_size; // count of byte
};
#endif

auto map_file(std::filesystem::path path) {
	return file_mapping{path};
}

}

