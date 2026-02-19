#pragma once

#include <filesystem>

#include "Date.h"

class FileSelectorPredicate
{
public:
	FileSelectorPredicate() {};
	virtual bool operator () (const std::filesystem::path& p) const = 0;

};



class PCAPFileSelectorByDate : public FileSelectorPredicate
{
	static const wchar_t* pcapExt; 

public:
	void SetDates(const Date& start, const Date& end)	{ startDate = start; endDate = end;	}

	bool operator () (const std::filesystem::path& p) const override;
	

protected:
	Date startDate;
	Date endDate;
	

};

