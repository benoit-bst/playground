/*
 * Goal: Decide whether a schedule can run with at most two jobs active simultaneously.
 * Example: Jobs (1,4), (2,3), (1,4) need three simultaneous slots, so return false.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 job_scheduling_with2jobs_allowed.cc -o /tmp/job_scheduling_with2jobs_allowed
 * Run: /tmp/job_scheduling_with2jobs_allowed
 */
#include <bits/stdc++.h>
using namespace std;

bool checkJobs(int startin[], int endin[], int n)
{
    if (n < 2)
        return true;

    // making a pair of starting and ending time of job
    vector<pair<int, int> > a;
    for (int i = 0; i < n; i++)
        a.emplace_back(startin[i], endin[i]);

    // sorting according to starting time of job
    ranges::sort(a);

    // starting first and second job simultaneously
    long long tv1 = a[0].second, tv2 = a[1].second;

    for (int i = 2; i < n; i++) {

        // Checking if starting time of next new job
        // is greater than ending time of currently
        // scheduled first job
        if (a[i].first >= tv1)
        {
            tv1 = tv2;
            tv2 = a[i].second;
        }

        // Checking if starting time of next new job
        // is greater than ending time of ocurrently
        // scheduled second job
        else if (a[i].first >= tv2)
            tv2 = a[i].second;

        else
            return false;
    }
    return true;
}

// Driver code
int main()
{
    {
        int startin[] = { 1, 2, 4 }; // starting time of jobs
        int endin[] = { 2, 3, 5 }; // ending times of jobs
        int n = sizeof(startin) / sizeof(startin[0]);
        cout << checkJobs(startin, endin, n); // YES
    }
    {
        int startin[] = { 1, 2, 1 }; // starting time of jobs
        int endin[] = { 4, 3, 4 }; // ending times of jobs
        int n = sizeof(startin) / sizeof(startin[0]);
        cout << checkJobs(startin, endin, n); // NO
    }
    return 0;
}
