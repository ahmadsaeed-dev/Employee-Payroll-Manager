# Employee Payroll Manager

A C++20 console program that calculates gross pay for hourly employees. Enter a name, ID, hourly rate and hours worked for each person, then use the menu to view the total, look up a name by ID or print the payroll report.

## Build and run

### Visual Studio

Open `Employee Payroll Manager.slnx` in Visual Studio with the Desktop development with C++ workload. The project uses the v145 toolset and C++20. Select **Debug** and **x64**, then press **Ctrl+F5**.

### GCC

From the repository root, run these commands in a Linux terminal.

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic "Employee Payroll Manager/main.cpp" "Employee Payroll Manager/Employee.cpp" -o payroll
./payroll
```

## Try it

Enter `2` for the employee count. Use one line per answer.

| Name | ID | Hourly rate | Hours worked | Expected gross pay |
| --- | ---: | ---: | ---: | ---: |
| Maya Cole | 101 | 20.00 | 37.5 | $750.00 |
| Jordan Lee | 102 | 25.50 | 40 | $1,020.00 |

1. Choose **1** to see `Total Payroll: $1770.00`.
2. Choose **2** and enter `102` to find Jordan Lee. Try `999` to check the missing-ID message.
3. Choose **3** to see each employee's hours, rate and gross pay.
4. Choose **4** to exit.

To check input handling, try a negative rate, an ID like `7a` or a letter at the menu. The program prompts again. A duplicate ID requires re-entering that employee's record.

## How it works

- The `Employee` class stores each employee's data. Its `gross_pay()` method multiplies hourly pay by hours worked.
- `main.cpp` allocates an array with `new[]` and releases it with `delete[]`. The menu functions receive a pointer to the array and the number of employees.
- The ID search uses a loop to check each employee until it finds a match. During entry, a second loop compares each new ID with previously entered IDs.

## Scope

The program accepts 1 to 100,000 employees per session to guard against accidentally allocating an oversized array. IDs must be unique positive integers. Rates and hours can be zero.

Records last for one session. This learning project uses one hourly rate, without overtime premiums, taxes or deductions. It uses `double` and displays two decimal places. The total uses unrounded pay, so it can differ by a cent from the sum of the displayed rows.
