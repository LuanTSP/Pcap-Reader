#pragma once

#include <string>

class Date
{
public:
	enum Months { Jan = 1, Feb, Mar, Apr, May, Jun, Jul, Aug, Sep, Oct, Nov, Dec };
	static constexpr uint8_t Days_in_Months[12] = { 31, 28, 30, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
public:
	Date() = default;
	Date(uint8_t day_, uint8_t month_, uint16_t year_);
	Date(const std::wstring& date);
	Date(uint32_t timeStamp); 

	Date& operator = (const Date& d);
	friend bool operator >= (const Date& d1, const Date& d2);
	friend bool operator <= (const Date& d1, const Date& d2);

	uint8_t Day;
	uint8_t Month;
	uint16_t Year;

private:	

	bool validate(uint8_t day_, uint8_t month_, uint16_t year_);
	
};

