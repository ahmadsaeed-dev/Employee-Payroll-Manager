#pragma once
#include <string>

class Employee
{
private:
	std::string emp_name;
	int emp_ID;
	double hourly_pay;
	double hours_worked;

public:
	void get_info();

	std::string get_name()const;
	int get_ID()const;
	double get_hourly_pay()const;
	double get_hours_worked()const;
	double gross_pay()const;
};