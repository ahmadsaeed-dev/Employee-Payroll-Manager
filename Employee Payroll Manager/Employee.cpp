#include "Employee.h"
#include <iostream>
#include <cmath>

using namespace std;

void Employee::get_info()
{
	string rest;
	// A blank line, spaces or tabs alone do not count as a name.
	while (true)
	{
		cout << "Name: ";
		if (!getline(cin, emp_name))
			return;

		bool valid = true;
		bool has_letter = false;

		for (int i = 0; i < emp_name.length(); i++)
		{
			unsigned char ch = emp_name[i];

			if (isalpha(ch))
				has_letter = true;
			else if (ch != ' ' && ch != '-' && ch != '\'' && ch != '.')
			{
				valid = false;
				break;
			}
		}

		if (valid && has_letter)
			break;

		cout << "Invalid name. Please enter a valid name." << endl;
	}

	while (true)
	{
		cout << "ID: ";
		cin >> emp_ID;
		if (cin.bad() || (cin.fail() && cin.eof()))
			return;

		// Check the number before clearing errors. Reject extra text such as "12abc".
		bool valid = !cin.fail() && emp_ID > 0;
		cin.clear();
		getline(cin, rest);
		if (valid && rest.find_first_not_of(" \t\r") == string::npos)
			break;

		cout << "Enter a positive whole number." << endl;
	}

	while (true)
	{
		cout << "Hourly rate: ";
		cin >> hourly_pay;
		if (cin.bad() || (cin.fail() && cin.eof()))
			return;

		bool valid = !cin.fail() && hourly_pay >= 0 && isfinite(hourly_pay);
		cin.clear();
		getline(cin, rest);
		if (valid && rest.find_first_not_of(" \t\r") == string::npos)
			break;

		cout << "Enter a rate of zero or more." << endl;
	}

	while (true)
	{
		cout << "Hours worked: ";
		cin >> hours_worked;
		if (cin.bad() || (cin.fail() && cin.eof()))
			return;

		bool valid = !cin.fail() && hours_worked >= 0 && isfinite(gross_pay());
		cin.clear();
		getline(cin, rest);
		if (valid && rest.find_first_not_of(" \t\r") == string::npos)
			break;

		cout << "Enter zero or more hours. The gross pay must fit in a double." << endl;
	}

	// Both values have passed the checks. Show -0 as 0.00 in the report.
	if (hourly_pay == 0)
		hourly_pay = 0;
	if (hours_worked == 0)
		hours_worked = 0;
}

string Employee::get_name()const
{
	return emp_name;
}

int Employee::get_ID()const
{
	return emp_ID;
}

double Employee::get_hourly_pay()const
{
	return hourly_pay;
}

double Employee::get_hours_worked()const
{
	return hours_worked;
}

double Employee::gross_pay() const
{
	return hourly_pay * hours_worked;
}