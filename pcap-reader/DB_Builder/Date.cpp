
#include <vector>
#include <iostream>
#include <sstream>
#include "Date.h"

constexpr char date_err[] = "Invalide date";

Date::Date(uint8_t day_, uint8_t month_, uint16_t year_)
{
	if (!validate(day_, month_, year_))
		throw std::exception(date_err);

}

Date::Date(const std::wstring& date)
{
	std::wstring token;
	std::wstringstream ss(date);
	std::vector<std::wstring> tokens;

	while (std::getline(ss, token, L'/'))
	{
		tokens.push_back(token);
	}

	if(tokens.size() != 3)
		throw std::exception(date_err);

	uint8_t d = stoi(tokens[0]);
	uint8_t m = stoi(tokens[1]);
	uint16_t y = stoi(tokens[2]);

	if (!validate(d, m, y))
		throw std::exception(date_err);

	Day = d;
	Month = m;	
	Year = y;
	

}

Date::Date(uint32_t timeStamp)
{
	time_t time = static_cast<time_t>(timeStamp);
	tm* tmi = gmtime(&time);

	Day = tmi->tm_mday;
	Month = tmi->tm_mon + 1;
	Year = tmi->tm_year + 1900;

}

bool Date::validate(uint8_t days, uint8_t month, uint16_t year)
{
	
	if (month == 0 || month > Dec )
		return false;

	if (year < 1900)     // to match C++ tm struct;
		return false;

    uint8_t max_days = Days_in_Months[month - 1];	
	
	if (month == Feb && (year & 0x00FF)) // handle February of a leap year
		max_days = 29;

	if (days == 0 || days > max_days)
		return false;


	return true;

}

Date& Date::operator = (const Date& d)
{
	if (this == &d)
		return *this;

	Year = d.Year;
	Month = d.Month;
	Day = d.Day;

	return *this;

}

bool operator >= (const Date& d1, const Date& d2)
{
	struct tm tm1 { 0 };
	struct tm tm2 {0};

	tm1.tm_year = d1.Year - 1900;
	tm1.tm_mon = d1.Month - 1;
	tm1.tm_mday = d1.Day;	

	tm2.tm_year = d2.Year - 1900;
	tm2.tm_mon = d2.Month - 1;
	tm2.tm_mday = d2.Day;

	time_t t1 = mktime(&tm1);
	time_t t2 = mktime(&tm2);

	return t1 >= t2;

}

bool operator <= (const Date& d1, const Date& d2)
{
	return d2 >= d1;

}