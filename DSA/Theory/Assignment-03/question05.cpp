
/*
A university requires a student to earn at least T credit hours to graduate. Courses form a directed
graph in which an edge (A, B) means course A is a prerequisite of course B. Implement a
program with the following requirements:
1. Course Information
 Each course must have:
o An integer ID.
o Credit hours.
o A type (Core or Elective).
 A course may have several prerequisites.
 A course can only be taken in a semester strictly after all its prerequisites have been
passed.
2. Graduation Requirements
 All core courses must be completed.
 Elective courses are chosen to reach at least T credit hours.
 If a chosen course (core or elective) has prerequisites, those prerequisites must also be
completed, and their credits count toward T.
 Therefore, any prerequisite of a core course is treated as required.
3. Graph Generation
 Take N (the number of courses) as user input.

 Randomly generate an N × N adjacency matrix with:
o No self-loops.
o No cycles.
 To guarantee this, generate edges only from a lower course ID to a higher course ID, so
that no two courses are prerequisites of each other, either directly or through a chain.
 Randomly assign each course:
o Between 1 and L credit hours (L = 8).
o Either Core or Elective type.
 Display all courses with their IDs, credit hours, types, and prerequisites.
 You may assume that the total credits of all courses are at least T.
4. Semester-wise Planning
 Write a function that uses the graph to produce a semester-wise plan that:
o Completes all core courses and their prerequisites.
o Completes at least T credit hours.
o Uses the minimum possible number of semesters.
o Takes no more than L credits in any semester.
 If the core courses and their prerequisites alone exceed T, the total completed credits must
equal that requirement.
 Among all plans that achieve the minimum number of semesters, choose the one with the
fewest total credits above T (i.e., total completed credits minus T).
 If several plans are still tied, any of them is accepted.
5. Output Requirements
 Print each semester with:
o Semester number.
o Course IDs.
o Total credit hours.
 Also display:
o Total credits completed.
o Number of credits above T.
6. Implementation Constraints
 Test the program with N ≤ 12 so that an exact search is feasible.
 You may assume that the total credits of all courses are at least T.
7. Sample Test Case
Input:
 T = 15
 L = 8
 N = 5

Courses:

Cours
e
Type Credit
s
Prerequisit
e
PF Core 5 None
DS Core 4 PF
PST Electiv
e
4 None
AI Core 4 PF
CN Electiv
e
2 None

Expected Output:
 1st Semester: PF, CN (7 credits)
 2nd Semester: DS, AI (8 credits)
Total credits: 15
Credits above T: 0
Note: Your program&#39;s output must use course IDs instead of course names.
*/

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX = 12;
const int L = 8;

class CoursePlanner
{
public:
    int N, T;

    // 1 means course i is a prerequisite of course j
    int adj[MAX][MAX];

    int credits[MAX];
    int core[MAX];

    // stores Core courses and their prerequisites
    bool required[MAX];

    // stores the courses selected for graduation
    bool selected[MAX];

    // stores the courses completed in earlier semesters
    bool done[MAX];

    // stores the courses in each semester
    int currentPlan[MAX][MAX];
    int bestPlan[MAX][MAX];

    int bestSemesterCount;
    int bestTotalCredits;

public:
    CoursePlanner(int n, int t)
    {
        N = n;
        T = t;

        bestSemesterCount = 100;
        bestTotalCredits = 100000;

        for (int i = 0; i < MAX; i++)
        {
            credits[i] = 0;
            core[i] = 0;
            required[i] = false;
            selected[i] = false;
            done[i] = false;

            for (int j = 0; j < MAX; j++)
            {
                adj[i][j] = 0;
                currentPlan[i][j] = 0;
                bestPlan[i][j] = 0;
            }
        }
    }

    // generate random courses and prerequisites
    void generateCourse()
    {
        int total = 0;

        // make sure total credits are at least T
        do
        {
            total = 0;

            for (int i = 0; i < N; i++)
            {
                credits[i] = rand() % L + 1;
                core[i] = rand() % 2;
                total += credits[i];
            }
        } while (total < T);

        // generate prerequisites
        // edges only go from lower ID to higher ID
        for (int i = 0; i < N; i++)
        {
            for (int j = i + 1; j < N; j++)
            {
                if (rand() % 100 < 25)
                    adj[i][j] = 1;
            }
        }
    }

    // display all courses and their prerequisites
    void display()
    {
        cout << "\nID\tCredits\tType\t\tPrerequisites\n";

        for (int i = 0; i < N; i++)
        {
            cout << i + 1 << "\t";
            cout << credits[i] << "\t";

            if (core[i] == 1)
                cout << "Core\t\t";
            else
                cout << "Elective\t";

            bool found = false;

            for (int j = 0; j < N; j++)
            {
                if (adj[j][i] == 1)
                {
                    cout << j + 1 << " ";
                    found = true;
                }
            }

            if (!found)
                cout << "None";

            cout << endl;
        }
    }

    // mark this course and all its prerequisites as required
    void markRequire(int course)
    {
        if (required[course])
            return;

        required[course] = true;

        for (int i = 0; i < N; i++)
        {
            if (adj[i][course] == 1)
                markRequire(i);
        }
    }

    // mark all Core courses and their prerequisites as required
    void findRequired()
    {
        for (int i = 0; i < N; i++)
        {
            if (core[i] == 1)
                markRequire(i);
        }
    }

    // calculate credits of selected courses
    int calculateCredits()
    {
        int total = 0;

        for (int i = 0; i < N; i++)
        {
            if (selected[i])
                total += credits[i];
        }

        return total;
    }

    // check that all prerequisites of selected courses are also selected
    bool checkPrerequisites()
    {
        for (int i = 0; i < N; i++)
        {
            if (selected[i])
            {
                for (int j = 0; j < N; j++)
                {
                    if (adj[j][i] == 1 && !selected[j])
                        return false;
                }
            }
        }

        return true;
    }

    // find the best semester plan
    void makePlan(int semester, int remaining)
    {
        // all selected courses have been scheduled
        if (remaining == 0)
        {
            int total = calculateCredits();

            // choose fewer semesters first, then fewer total credits
            if (semester < bestSemesterCount ||
                (semester == bestSemesterCount && total < bestTotalCredits))
            {
                bestSemesterCount = semester;
                bestTotalCredits = total;

                // save this plan
                for (int i = 0; i < MAX; i++)
                {
                    for (int j = 0; j < MAX; j++)
                        bestPlan[i][j] = currentPlan[i][j];
                }
            }

            return;
        }

        // stop if this plan cannot improve the best plan
        if (semester >= bestSemesterCount)
            return;

        bool ready[MAX] = {false};
        bool group[MAX] = {false};

        // find courses whose prerequisites are already completed
        for (int i = 0; i < N; i++)
        {
            if (selected[i] && !done[i])
            {
                bool possible = true;

                for (int j = 0; j < N; j++)
                {
                    if (adj[j][i] == 1 && !done[j])
                        possible = false;
                }

                if (possible)
                    ready[i] = true;
            }
        }

        // try different combinations of courses for this semester
        makeSemester(0, semester, 0, remaining, ready, group);
    }

    // try different course groups for one semester
    void makeSemester(int index, int semester,
                      int semesterCredits, int remaining,
                      bool ready[], bool group[])
    {
        if (index == N)
        {
            // check if no course was selected for this semester
            bool empty = true;

            for (int i = 0; i < N; i++)
            {
                if (group[i])
                    empty = false;
            }

            if (empty)
                return;

            // mark these courses as completed
            int takenCount = 0;

            for (int i = 0; i < N; i++)
            {
                if (group[i])
                {
                    done[i] = true;
                    currentPlan[semester][i] = 1;
                    takenCount++;
                }
            }

            // make a plan for the next semester
            makePlan(semester + 1, remaining - takenCount);

            // undo these changes before trying another group
            for (int i = 0; i < N; i++)
            {
                if (group[i])
                {
                    done[i] = false;
                    currentPlan[semester][i] = 0;
                }
            }

            return;
        }

        // option 1: do not take this course
        group[index] = false;

        makeSemester(index + 1, semester,
                     semesterCredits, remaining, ready, group);

        // option 2: take this course if it is available
        // and the credit limit is not exceeded
        if (ready[index] && semesterCredits + credits[index] <= L)
        {
            group[index] = true;

            makeSemester(index + 1, semester,
                         semesterCredits + credits[index], remaining,
                         ready, group);

            group[index] = false;
        }
    }

    // try all possible course selections
    void findBest(int index)
    {
        // all courses have been considered
        if (index == N)
        {
            // every required course must be selected
            for (int i = 0; i < N; i++)
            {
                if (required[i] && !selected[i])
                    return;
            }

            // all prerequisites of selected courses must be selected
            if (!checkPrerequisites())
                return;

            int total = calculateCredits();

            // total credits must be at least T
            if (total < T)
                return;

            int requiredCredits = 0;

            for (int i = 0; i < N; i++)
            {
                if (required[i])
                    requiredCredits += credits[i];
            }

            // if required credits exceed T, do not select extra courses
            if (requiredCredits > T && total != requiredCredits)
                return;

            int remaining = 0;

            // reset completed courses and count selected courses
            for (int i = 0; i < N; i++)
            {
                done[i] = false;

                if (selected[i])
                    remaining++;
            }

            // make a semester plan for these selected courses
            makePlan(0, remaining);
            return;
        }

        // option 1: select this course
        selected[index] = true;
        findBest(index + 1);

        // option 2: do not select this course
        selected[index] = false;
        findBest(index + 1);
    }

    // display the best semester plan
    void displayPlan()
    {
        if (bestSemesterCount == 100)
        {
            cout << "\nNo valid plan found.\n";
            return;
        }

        cout << "\n========== OPTIMAL SEMESTER PLAN ==========\n";

        for (int s = 0; s < bestSemesterCount; s++)
        {
            int total = 0;
            cout << "\nSemester " << s + 1 << ": ";

            for (int i = 0; i < N; i++)
            {
                if (bestPlan[s][i] == 1)
                {
                    cout << i + 1 << " ";
                    total += credits[i];
                }
            }

            cout << "\nTotal Credits: " << total << endl;
        }

        cout << "\nTotal Credits Completed: " << bestTotalCredits;
        cout << "\nCredits Above T: " << bestTotalCredits - T;
        cout << "\nTotal Semesters: " << bestSemesterCount << endl;
    }

    // run the complete program
    void solve()
    {
        generateCourse();
        display();
        findRequired();
        findBest(0);
        displayPlan();
    }
};

int main()
{
    srand(time(0));

    int T, N;

    cout << "Enter required credits (T): ";
    cin >> T;

    cout << "Enter number of courses (N): ";
    cin >> N;

    if (N < 1 || N > MAX || T < 1 || T > N * L)
    {
        cout << "Invalid input.\n";
        return 0;
    }

    CoursePlanner planner(N, T);
    planner.solve();

    return 0;
}
