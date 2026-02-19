
#include <iostream>
#include <cassert>
#include <sstream>
#include "DirectoryScanner.h"


using namespace std;
using namespace std::filesystem;

void DirectoryScanner::Reset()
{
	rootDir = L"";
	fileList.clear();
}

void DirectoryScanner::Scan()
{

	assert(!rootDir.empty() && "Root directory is empty");

	recursive_directory_iterator itr(rootDir, directory_options::skip_permission_denied);

	for (auto p = begin(itr); p != end(itr); p++)
	{
			try
			{
				if (!(*predicate)(p->path()))
					continue;

				fileList.push_back(p->path());

			}
			catch (filesystem_error& e)
			{
				cout << e.what() << endl;
			}
			catch (exception& e)
			{
				cout << e.what() << endl;
			}
		
	}
	
}


