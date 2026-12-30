#include "Employee.h"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

void total_payroll(Employee* emp_ptr, int num_of_employees);
void search_emp_by_ID(Employee* emp_ptr, int num_of_emps);
void payroll_report(Employee* emp_ptr, int num_of_emps);

int main()
{
	int choice;
	int num_of_emps = 0;
	string rest;
	const int MAX_EMPLOYEES = 100000;  // Avoid allocating a huge array by mistake.

	cout << "==== Welcome to the Employee Payroll Manager ====\n";

	while (true)
	{
		cout << "Enter the number of employees: ";
		cin >> num_of_emps;
		// Stop if the input stream is closed or broken.
		if (cin.bad() || (cin.fail() && cin.eof()))
			return 0;

		bool valid = !cin.fail() && num_of_emps > 0 && num_of_emps <= MAX_EMPLOYEES;
		cin.clear();          // Let cin read again after a failed number.
		getline(cin, rest);   // Take the remaining characters off this line.

		// Only spaces or tabs should follow the number.
		if (valid && rest.find_first_not_of(" \t\r") == string::npos)
			break;

		cout << "Enter a whole number from 1 to " << MAX_EMPLOYEES << "." << endl;
	}

	Employee* emp_ptr = new Employee[num_of_emps];

	for (int i = 0; i < num_of_emps; i++)    //getting employees info
	{
		cout << "Employee " << i + 1 << endl;
		bool duplicate;
		do
		{
			duplicate = false;
			emp_ptr[i].get_info();
			if (!cin)
			{
				delete[] emp_ptr;
				return 0;
			}

			// Compare this ID with the employees already entered.
			for (int j = 0; j < i; j++)
			{
				if (emp_ptr[i].get_ID() == emp_ptr[j].get_ID())
				{
					cout << "ID already in use. Re-enter this employee." << endl;
					duplicate = true;
					break;
				}
			}
		} while (duplicate);
		cout << "\n";
	}

	do
	{
		cout << "=== Choose from the menu ===" << endl;
		cout << "1. Total Payroll " << endl;
		cout << "2. search employee by ID " << endl;
		cout << "3. Payroll Report " << endl;
		cout << "4. Exit" << endl;
		cin >> choice;
		if (cin.bad() || (cin.fail() && cin.eof()))
			break;

		bool valid = !cin.fail();
		cin.clear();
		getline(cin, rest);
		if (!valid || rest.find_first_not_of(" \t\r") != string::npos)
			choice = 0;  // Use the existing default case for invalid input.
		cout << "\n";

		switch (choice)
		{
			case 1:
			{
				total_payroll(emp_ptr, num_of_emps);
				cout << "\n";
			}
			break;

			case 2:
			{
				search_emp_by_ID(emp_ptr, num_of_emps);
				cout << "\n";
			}
			break;

			case 3:
			{
				payroll_report(emp_ptr, num_of_emps);
				cout << "\n";
			}
			break;

			case 4:
			{
				cout << "Program Ending......" << endl;
			}
			break;

			default:
			{
				cout << "Invalid option" << endl;
				cout << "\n";
			}
		}

	} while (choice != 4 && cin);

	delete[] emp_ptr;
	return 0;
}

void total_payroll(Employee* emp_ptr, int num_of_employees)
{
	double total_payroll = 0;

	for (int i = 0; i < num_of_employees; i++)
	{
		total_payroll += emp_ptr[i].gross_pay();
	}

	if (!isfinite(total_payroll))
	{
		cout << "Total payroll is too large to display." << endl;
		return;
	}

	cout << "Total Payroll: $" << fixed << setprecision(2) << total_payroll << endl;
}

void search_emp_by_ID(Employee* emp_ptr, int num_of_emps)
{
	int temp_ID;
	bool found = false;

	string rest;
	while (true)
	{
		cout << "Enter employee ID to search: ";
		cin >> temp_ID;
		if (cin.bad() || (cin.fail() && cin.eof()))
			return;

		bool valid = !cin.fail() && temp_ID > 0;
		cin.clear();
		getline(cin, rest);
		if (valid && rest.find_first_not_of(" \t\r") == string::npos)
			break;

		cout << "Enter a positive whole number." << endl;
	}

	for (int i = 0; i < num_of_emps; i++)
	{
		if (temp_ID == emp_ptr[i].get_ID())
		{
			cout << "Employee Found " << endl;
			cout << "Name: " << emp_ptr[i].get_name() << endl;

			found = true;
			break;
		}
	}

	if (!found)
	{
		cout << "Employee not found" << endl;
	}
}

void payroll_report(Employee* emp_ptr, int num_of_emps)
{
	int name_width = 20;

	// Find the longest employee name.
	for (int i = 0; i < num_of_emps; i++)
	{
		if (emp_ptr[i].get_name().length() > name_width)
			name_width = static_cast<int>(emp_ptr[i].get_name().length());
	}

	name_width += 3;

	cout << "---------------- PAYROLL REPORT ----------------\n";

	cout << left
		<< setw(12) << "ID"
		<< setw(name_width) << "Name"
		<< right
		<< setw(10) << "Hours"
		<< setw(12) << "Rate ($)"
		<< setw(15) << "Gross Pay ($)" << endl;

	cout << string(name_width + 49, '-') << endl;

	cout << fixed << setprecision(2);

	for (int i = 0; i < num_of_emps; i++)
	{
		cout << left
			<< setw(12) << emp_ptr[i].get_ID()
			<< setw(name_width) << emp_ptr[i].get_name()
			<< right
			<< setw(10) << emp_ptr[i].get_hours_worked()
			<< setw(12) << emp_ptr[i].get_hourly_pay()
			<< setw(15) << emp_ptr[i].gross_pay()
			<< endl;
	}

	cout << string(name_width + 49, '-') << endl;
}