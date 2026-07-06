#include <iostream>
#include <thread>
#include <mutex>
#include <string>
#include <chrono>

using namespace std;
mutex outputMutex;
void countUp()
{
for (int i = 0; i <= 20; i++)
{
lock_guard<mutex> lock(outputMutex);
cout << "Thread 1 counting up: " << i << endl;
this_thread::sleep_for(chrono::milliseconds(100));
}
}
void countDown()
{
for (int i = 20; i >= 0; i--)
{
lock_guard<mutex> lock(outputMutex);
cout << "Thread 2 counting down: " << i << endl;
this_thread::sleep_for(chrono::milliseconds(100));
}
}
int main()
{
string runName;
cout << "Enter a short name for this program run: ";
getline(cin, runName);

if (runName.empty())
{
    runName = "Concurrency Counter Demo";
}

if (runName.length() > 30)
{
    runName = runName.substr(0, 30);
}

cout << endl;
cout << "Program Name: " << runName << endl;
cout << "Starting Thread 1." << endl;

thread firstThread(countUp);
firstThread.join();

cout << "Thread 1 finished." << endl;
cout << "Starting Thread 2." << endl;

thread secondThread(countDown);
secondThread.join();

cout << "Thread 2 finished." << endl;
cout << "Program complete." << endl;

return 0;
}
