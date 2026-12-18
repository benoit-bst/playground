/*
Goal: Decide whether every course can be completed given prerequisite pairs.
Example: 2 courses, [(1, 0)] -> true; [(1, 0), (0, 1)] -> false.
Difficulty: Medium. Time and extra space: O(V + E).
Contract: Courses are numbered [0, course_count). Each pair is (course,
          prerequisite). Duplicate edges are allowed; self-loops are cycles.
          Negative count or invalid endpoints throw invalid_argument.
          Zero courses with no prerequisites returns true.
Approach: Kahn's topological sort repeatedly removes zero-indegree courses.
          If fewer than V courses are removed, the remaining graph has a cycle.
Compile (from this directory): g++ -std=c++20 course_schedule.cc -o /tmp/course_schedule
Run: /tmp/course_schedule
*/
#include <bits/stdc++.h>
using namespace std;

bool can_finish_courses(int course_count, span<const pair<int, int>> prerequisites) {
    if (course_count < 0) throw invalid_argument("negative course count");
    vector<vector<int>> following(course_count);
    vector<size_t> indegree(course_count, 0);
    for (const auto& [course, prerequisite] : prerequisites) {
        if (course < 0 || course >= course_count
            || prerequisite < 0 || prerequisite >= course_count) {
            throw invalid_argument("invalid course endpoint");
        }
        following[prerequisite].push_back(course);
        ++indegree[course];
    }
    queue<int> ready;
    for (int course = 0; course < course_count; ++course) {
        if (indegree[course] == 0) ready.push(course);
    }
    int completed = 0;
    while (!ready.empty()) {
        const int course = ready.front();
        ready.pop();
        ++completed;
        for (const int next : following[course]) {
            if (--indegree[next] == 0) ready.push(next);
        }
    }
    return completed == course_count;
}

int main() {
    const array prerequisites{pair{1, 0}, pair{2, 1}};
    cout << boolalpha << can_finish_courses(3, prerequisites) << '\n'; // true
    return 0;
}
