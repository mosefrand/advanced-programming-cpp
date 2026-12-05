#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>			//stringstream
#include <algorithm>		//sort
#include <utility>			//multimap
using namespace std;

void add_task(vector<string> input, multimap<int, string>& priority_task, map<string, string>& task_status)
{
	int tempPriority;
	tempPriority = stoi(input[2]);		// converting a string that contains an int to an int variable
	priority_task.insert({tempPriority , input[1]});
	task_status[input[1]] = "TODO";
}

void add_employee(vector<string> input, vector<string>& employeesList)
{
	employeesList.push_back(input[1]);
}

void assign_employee(vector<string> input, vector<string> employeesList, map<string, vector<string>>& employee_tasks, map<string, string>& task_status)
{
	for(auto iterator : employeesList)		// iterationg the list of employees to find the one we want 
	{
		if(iterator == input[2])
		{
			employee_tasks[iterator].push_back(input[1]);
		}
	}	

	for(auto& iterator : task_status)		// iterating task_status vector to find the assigned task and change its status
	{
		if(iterator.first == input[1])
		{
			iterator.second = "ONGOING";
		}
	}	
}

void finish_task(vector<string> input, map<string, string>& task_status)
{
	for(auto iterator = task_status.begin() ; iterator != task_status.end() ; iterator++)		// trying to find the task tha must be finished, by iterator
	{
		if(iterator->first == input[1])
		{
			iterator->second = "DONE";
		}
	}
}

void report_all(vector<string> input, map<string, string> task_status)
{
	int TODOcount = 0, ONGOINGcount = 0, DONEcount = 0;
	for(auto iterator = task_status.begin() ; iterator != task_status.end() ; iterator++)
	{
		if(iterator->second == "TODO")
		{
			TODOcount++;
		}
		else if(iterator->second == "ONGOING")
		{
			ONGOINGcount++;
		}
		else if(iterator->second == "DONE")
		{
			DONEcount++;
		}
	}
	cout << "TODO: " << TODOcount << endl
	      << "ONGOING: " << ONGOINGcount << endl
	       << "DONE: " << DONEcount << endl;
}

void printOngoing(vector<pair<int, string>> ongoingTasks, map<string, vector<string>> employee_tasks)
{
	vector<string> empsSameTask;
	for(int i = 0 ; i < ongoingTasks.size() ; i++)		// main loop
	{
		cout << ongoingTasks[i].second << " (" << ongoingTasks[i].first << "): ";
		for(auto iterator : employee_tasks)
		{
			for(int j = 0 ; j < iterator.second.size() ; j++)		// checking employees's tasks 
			{
				if(ongoingTasks[i].second == iterator.second[j])		// same task?
				empsSameTask.push_back(iterator.first);		// saving employee of that ongoing task in a vector
			}
		}
		for(int t = 0 ; t < empsSameTask.size() ; t++)		// printing the employee names with the task of main loop
		{
			cout << empsSameTask[t];
			if(t != empsSameTask.size() - 1)		// , between names but not at the end
			{
				cout << ", ";
			}
			else
			cout << endl;
		}
		empsSameTask.clear();		// clearing the vector to use it for other tasks 
	}
}

void findOngoingTasks(multimap<int, string> priority_task, map<string, string> task_status, map<string, vector<string>> employee_tasks)
{
	vector<pair<int, string>> ongoingTasks;
	for(auto itPriorityTask : priority_task)		// iterating to find wanted task and accessing its priority
	{												// in priority_task multimap, keys(priorities) are already sorted according to the feature of multimaps
		for(auto itTaskStatus : task_status)		// iterating to find wanted task and accessing its status
		{
			if(itTaskStatus.first == itPriorityTask.second && itTaskStatus.second == "ONGOING")
			ongoingTasks.push_back(itPriorityTask);
		}
	}
	sort(ongoingTasks.begin(), ongoingTasks.end());		// sorting tasks by their alphabet priority (for same priority tasks)
	printOngoing(ongoingTasks, employee_tasks);
	ongoingTasks.clear();		// clearing the vector for probable next reports 
}

void printDoneTasks(vector<string> input, int done)
{
	cout << input[2] << " has done " << done << " tasks." << endl;
}

void EmpDoneTasks(vector<string> input, map<string, vector<string>> employee_tasks, map<string, string> task_status)
{
	int done = 0;
	for(auto itEmpTasks : employee_tasks)		// trying to find the wanted employee and accessing his/her tasks
	{
		if(input[2] == itEmpTasks.first)		// same employee?
		{
			for(int i = 0 ; i < itEmpTasks.second.size() ; i++)		// trying to find his/her DONE task
			{
				for(auto itTaskStatus : task_status)		// iterating his/her tasks to find DONE ones
				{
					if(itTaskStatus.first == itEmpTasks.second[i] && itTaskStatus.second == "DONE")
					done++;
				}
			}
		}
	}
	printDoneTasks(input, done);
}

void printOngoingTasks(vector<string> input, vector<string> ongoing_tasks)
{
	if(ongoing_tasks.size() == 0)
	{
		cout << input[2] << " is currently not working on any tasks." << endl;
	}
	else
	{
		cout << input[2] << " is currently working on these tasks:" << endl;
		for(int i = 0 ; i < ongoing_tasks.size() ; i++)
		{
			cout << i+1 << ". " << ongoing_tasks[i] << endl;
		}
	}
}

void EmpOngoingTasks(vector<string> input, map<string, vector<string>> employee_tasks, map<string, string> task_status)
{
	vector<string> ongoing_tasks;
	for(auto itEmpTasks : employee_tasks)		// trying to find wanted employee and accessing his/her tasks
	{
		if(input[2] == itEmpTasks.first)		// same employee?
		{
			for(int i = 0 ; i < itEmpTasks.second.size() ; i++)		// trying to find his/her ONGOING tasks
			{
				for(auto itTaskStatus : task_status)
				{
					if(itTaskStatus.first == itEmpTasks.second[i] && itTaskStatus.second == "ONGOING")
					ongoing_tasks.push_back(itTaskStatus.first);		// saving his/her ONGOING tasks in a vector
				}
			}
		}
	}
	printOngoingTasks(input, ongoing_tasks);
	ongoing_tasks.clear();
}

int main()
{
	string command;
	string tempInput;		// for extracting command's words
	vector<string> input;
	multimap<int, string> priority_task;
	map<string, string> task_status; 
	vector<string> employeesList;
	map<string, vector<string>> employee_tasks;

	while(getline(cin , command))
	{
		stringstream ss(command);
		while(ss >> tempInput)		// reading each word from the stream and saving it in a vector
		input.push_back(tempInput);

		if(input[0] == "add_task")
	    {
			add_task(input, priority_task, task_status);
		}
		else if(input[0] == "add_employee")
		{
			add_employee(input, employeesList);
		}
		else if(input[0] == "assign_employee")
		{
			assign_employee(input, employeesList, employee_tasks, task_status);
		}
		else if(input[0] == "finish_task")
		{
			finish_task(input, task_status);
		}
		else if(input[0] == "report")
		{
			if(input[1] == "all")
			{
				report_all(input, task_status);
			}	
			else if(input[1] == "ongoing")
			{
				findOngoingTasks(priority_task, task_status, employee_tasks);
			}
			else if(input[1] == "employee") 
			{
				EmpDoneTasks(input, employee_tasks, task_status);
				EmpOngoingTasks(input, employee_tasks, task_status);	
			}
		}
		input.clear();	// clearing vector to recieve new command 
	}
	return 0;
}
