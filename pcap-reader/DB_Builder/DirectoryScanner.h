#pragma once

#include <filesystem>
#include <vector>

#include "FileSelectorPredicates.h"


class DirectoryScanner
{
	
public:
	DirectoryScanner() = default;
	void SetRootDir(std::wstring rootDir_) { rootDir = rootDir_; }
	std::vector<std::filesystem::path>* GetSelectedFiles() { return &fileList; }
	void SetFileSelectionPredicate(const FileSelectorPredicate& pred) { predicate = &pred; }
	void Scan();
	void Reset();

private:
	std::wstring rootDir;
	std::vector<std::filesystem::path> fileList;
	const FileSelectorPredicate* predicate;
};

