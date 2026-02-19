
#include "DBFormats.h"


DBFormat GetDBFormatByExt(const std::wstring& ext)
{
	for (const auto& [key, value] : DBFileExt)
	{
		if (value == ext)
			return key;
	}

	return DBFormat::Undefined;
}