// DSAproject.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <iostream>
using namespace std;

class Process {
public:
int pid;
int burstTime;       
int remainingTime;
int arrivalTime;
int completionTime;
int waitingTime;
int turnaroundTime;
Process* next;       
Process(int id, int burst) : pid(id), burstTime(burst), remainingTime(burst),arrivalTime(0), completionTime(0), waitingTime(0),turnaroundTime(0), next(NULL) {}
};

class Processlist {
private:
Process* head; 
public:

Processlist():head(NULL){}

// Function to add a process to the linked list
void addProcess(int pid, int burstTime) 
{Process* newProcess=new Process(pid, burstTime);
if(!head)
{head=newProcess;
newProcess->next=head;} 
else
{Process* temp = head;
 do {
 if (temp->pid == pid) 
{ cout << "**ERROR: Process with PID  " << pid << "  already exists.**" << endl;
 delete newProcess;
  return;}
 temp = temp->next;
 }
 while (temp != head);

while(temp->next!=head)
temp=temp->next;
temp->next=newProcess;
newProcess->next=head;}
}

// Function to implement Round Robin Scheduling
void roundRobin(int timeQuantum, int contextswitching=0) 
{if(!head) 
{cout<<"**NO PROCESS to SCHEDULE**"<<endl; 
return;}
if(timeQuantum<=0) 
{cout<<"**INVALID time quantum! It must be greater than zero.**"<<endl;
return;}
Process* temp=head;
int time=0;
bool done; 
do
{done=true;
do
{if(temp->remainingTime>0) 
{done=false;
if(temp->remainingTime>timeQuantum)
{time += timeQuantum;
temp->remainingTime -= timeQuantum;
cout<<"Process "<<temp->pid<<" executed for "<<timeQuantum<<" units."<<endl;
cout<<"Remaining time: "<<temp->remainingTime<<endl;
cout<<"--------------------"<<endl;} 
else 
{time += temp->remainingTime;
temp->completionTime=time;
cout<<"Process "<<temp->pid<<" executed for "<<temp->remainingTime<<" units and FINISHED."<<endl;
temp->remainingTime=0;}
time += contextswitching;
}
temp=temp->next;}
while(temp!=head);
}while(!done);

cout<<"---------------------------------------"<<endl;
cout<<":::All processes completed execution:::"<<endl;
cout<<"---------------------------------------"<<endl;

temp=head;
double totalTurnaround=0, totalWaiting=0;
int count=0;
do {
temp->turnaroundTime=temp->completionTime - temp->arrivalTime;
temp->waitingTime=temp->turnaroundTime - temp->burstTime;
totalTurnaround += temp->turnaroundTime;
totalWaiting += temp->waitingTime;
count++;

cout<<"Process "<<temp->pid <<":"<<endl;
cout<<"Completion Time: "<<temp->completionTime<<endl;
cout<<"Turnaround Time: "<<temp->turnaroundTime<<endl;
cout<<"Waiting Time: "<<temp->waitingTime<<endl;
temp=temp->next;
} 
while (temp != head);

cout<<"---------------------------------------"<<endl;
cout<<"Average Turnaround Time: "<<fixed<<cout.precision(2)<<totalTurnaround/count<<endl;
cout<<"Average Waiting Time: "<<fixed<<cout.precision(2)<<totalWaiting/count<<endl;}
};


int _tmain(int argc, _TCHAR* argv[])
{Processlist pm;

pm.addProcess(1,6); // Process 1 with burst time 6
pm.addProcess(2,12);  // Process 2 with burst time 12
pm.addProcess(3,5);// Process 3 with burst time 5

int timeQuantum; // Time quantum
do{
cout<<"Enter Time Quantum (positive integer): ";
cin>>timeQuantum;
if(timeQuantum<=0) 
{cout<<"**INVALID input.Time quantum must be greater than zero.**"<<endl;}
}while(timeQuantum <= 0);

int contextswitching=1;

cout<<"------------------------------------------"<<endl;
cout<<" Round Robin Scheduling (Time Quantum= "<<timeQuantum<<"):"<<endl;
cout<<"------------------------------------------"<<endl;
pm.roundRobin(timeQuantum,contextswitching);
 system("pause");
	return 0;
}

