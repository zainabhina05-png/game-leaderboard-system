#include <iostream>

#include <fstream>

#include <string>

#include <windows.h>

#include <conio.h>

#include <sstream>

#include <vector>

#include <cstdlib>

#include <ctime>

using namespace std;

#define COLOR_DEFAULT 7

#define COLOR_HEADER 11
#define COLOR_SUCCESS 10
#define COLOR_ERROR 12
#define COLOR_WARNING 14
#undef COLOR_MENU
#define COLOR_MENU 13

void setColor(int color)
{

    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);

}

void clearScreen()
{
    system("cls");

}

void printHeader(string title)
{

    setColor(COLOR_HEADER);
    cout << "\n============================================\n";
    cout << "   " << title << "\n";
    cout << "============================================\n";
    setColor(COLOR_DEFAULT);
}

const string AVAILABLE_DATES[] = {

    "15/10", "18/10", "20/10", "22/10", "25/10", "28/10", "30/10"
};
const int NUM_DATES = 7;

class Player
{

public:

    string name;
    int age;
    string role;

    Player() {}

    Player(string n, int a, string r) : name(n), age(a), role(r) {}

};

class Team
{
public:
    string teamName;
    string ownerName;
    Player captain;
    Player viceCaptain;
    int matchesPlayed;
    int matchesWon;
    int matchesLost;
    int points;

    Team() : matchesPlayed(0), matchesWon(0), matchesLost(0), points(0) {}

    Team(string tName, string oName, Player cap, Player vCap)

        : teamName(tName), ownerName(oName), captain(cap), viceCaptain(vCap),
          matchesPlayed(0), matchesWon(0), matchesLost(0), points(0)
    {
    }
};

class Match
{
public:
    string team1;
    string team2;
    string date;
    bool completed;
    string winner;

    Match() {}
    Match(string t1, string t2, string d) : team1(t1), team2(t2), date(d), completed(false), winner("Pending") {}

};

#define MAX_LOGS 100
class LogStack
{
    string stack[MAX_LOGS];

    int top;

public:
    LogStack() { top = -1; }

    bool isFull() { return top == MAX_LOGS - 1; }

    bool isEmpty() { return top == -1; }

    void push(string x)
    {
        if (!isFull())
            stack[++top] = x;

        else
            cout << "Log Stack Overflow" << endl;
    }

    string pop()
    {
        if (!isEmpty())
        {
            return stack[top--];

        }
        return "Stack Underflow";
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "No recent activity." << endl;
            return;
        }
        cout << "Recent Activity Log: " << endl;
        for (int i = top; i >= 0; i--)
        {
            cout << " - " << stack[i] << endl;
        }
        cout << endl;
    }
};

#define QUEUE_SIZE 100
class MatchQueue
{
    Match q[QUEUE_SIZE];
    int frontIndex, rearIndex;

public:
    MatchQueue()
    {
        frontIndex = -1;
        rearIndex = -1;
    }

    bool isFull() { return rearIndex == QUEUE_SIZE - 1; }

    bool isEmpty() { return (frontIndex == -1 || frontIndex > rearIndex); }

    void enqueue(Match element)
    {
        if (!isFull())
        {
            if (frontIndex == -1)
            {
                frontIndex = 0;
            }
            q[++rearIndex] = element;
        }
        else
        {
            cout << "Schedule Queue Overflow!" << endl;
        }
    }

    Match dequeue()
    {
        Match empty;
        if (!isEmpty())
        {
            return q[frontIndex++];
        }
        else
        {
            cout << "Queue Underflow!" << endl;
            return empty;
        }
    }

    void showQueue()
    {
        if (isEmpty())
        {
            cout << "No matches scheduled." << endl;
            return;
        }

        cout << "\nUpcoming Matches:\n";
        cout << "---------------------------------------------------------\n";
        cout << "Team 1                vs    Team 2                Date\n";
        cout << "---------------------------------------------------------\n";
        for (int i = frontIndex; i <= rearIndex; i++)
        {
            if (q[i].completed)
                continue;
            cout.width(22);
            cout << left << q[i].team1;
            cout << "vs    ";
            cout.width(22);
            cout << left << q[i].team2;
            cout << q[i].date << endl;
        }
        cout << endl;
    }

    Match *getMatch(int index)
    {
        if (isEmpty())
            return nullptr;
        if (index < frontIndex || index > rearIndex)
            return nullptr;
        return &q[index];
    }
    int getFront() { return frontIndex; }
    int getRear() { return rearIndex; }
};

struct Node
{

    Team data;
    Node *link;
};

class TeamLinkedList
{

    Node *head;

public:
    TeamLinkedList() { head = NULL; }

    void insertAtEnd(Team value)
    {
        Node *newNode = new Node;
        newNode->data = value;
        newNode->link = NULL;

        if (head == NULL)
        {
            head = newNode;
            return;
        }
        Node *temp = head;

        while (temp->link != NULL)
            temp = temp->link;
        temp->link = newNode;

    }

    Team *search(string name)
    {
        Node *temp = head;
        while (temp != NULL)
        {
            if (temp->data.teamName == name)
            {
                return &temp->data;
            }
            temp = temp->link;
        }
        return NULL;
    }

    int count()
    {
        int c = 0;
        Node *temp = head;
        while (temp != NULL)
        {
            c++;
            temp = temp->link;
        }
        return c;
    }

    void sortDataByPoints()
    {

        if (head == NULL)
            return;

        bool swapped;
        Node *ptr1;
        Node *lptr = NULL;

        do
        {
            swapped = false;
            ptr1 = head;

            while (ptr1->link != lptr)
            {

                if (ptr1->data.points < ptr1->link->data.points)
                {

                    Team temp = ptr1->data;
                    ptr1->data = ptr1->link->data;
                    ptr1->link->data = temp;
                    swapped = true;
                }
                ptr1 = ptr1->link;
            }
            lptr = ptr1;

        } while (swapped);
    }

    void display()
    {
        Node *temp = head;
        if (temp == NULL)
        {
            cout << "No teams registered.\n";
            return;
        }
        cout << "\nRegistered Teams:\n";
        cout << "---------------------------------------------------------\n";
        cout << "Team Name             Captain               Points\n";
        cout << "---------------------------------------------------------\n";
        while (temp != NULL)
        {
            cout.width(22);
            cout << left << temp->data.teamName;
            cout.width(22);
            cout << left << temp->data.captain.name;
            cout << temp->data.points << endl;
            temp = temp->link;
        }
        cout << endl;
    }

    Node *getHead() { return head; }

};

void saveSystemState(TeamLinkedList &teams, MatchQueue &matches)
{

    ofstream teamFile("teams.txt");

    Node *temp = teams.getHead();
    while (temp != NULL)
    {
        teamFile << temp->data.teamName << ","
                 << temp->data.ownerName << ","
                 << temp->data.captain.name << ","
                 << temp->data.captain.age << ","
                 << temp->data.viceCaptain.name << ","
                 << temp->data.viceCaptain.age << ","
                 << temp->data.points << ","
                 << temp->data.matchesPlayed << ","
                 << temp->data.matchesWon << ","
                 << temp->data.matchesLost << endl;
        temp = temp->link;
    }
    teamFile.close();

    ofstream matchFile("matches.txt");
    if (!matches.isEmpty())
    {
        for (int i = matches.getFront(); i <= matches.getRear(); i++)
        {
            Match *m = matches.getMatch(i);
            if (m != nullptr)
            {
                matchFile << m->team1 << "," << m->team2 << "," << m->date << ","
                          << m->completed << "," << m->winner << endl;
            }
        }
    }
    matchFile.close();
}

void loadSystemState(TeamLinkedList &teams, MatchQueue &matches)
{
    ifstream teamFile("teams.txt");
    if (teamFile.is_open())
    {
        string line;
        while (getline(teamFile, line))
        {
            stringstream ss(line);
            string item;
            string tName, oName, cName, vName;
            int cAge, vAge, pts, mp, mw, ml;

            getline(ss, tName, ',');
            getline(ss, oName, ',');
            getline(ss, cName, ',');

            getline(ss, item, ',');
            cAge = stoi(item);
            getline(ss, vName, ',');
            getline(ss, item, ',');
            vAge = stoi(item);
            getline(ss, item, ',');
            pts = stoi(item);
            getline(ss, item, ',');
            mp = stoi(item);
            getline(ss, item, ',');
            mw = stoi(item);
            getline(ss, item, ',');
            ml = stoi(item);

            Player cap(cName, cAge, "Captain");
            Player vcap(vName, vAge, "Vice-Captain");
            Team t(tName, oName, cap, vcap);
            t.points = pts;
            t.matchesPlayed = mp;
            t.matchesWon = mw;
            t.matchesLost = ml;

            teams.insertAtEnd(t);
        }
        teamFile.close();
    }

    ifstream matchFile("matches.txt");
    if (matchFile.is_open())
    {
        string line;
        while (getline(matchFile, line))
        {
            stringstream ss(line);
            string t1, t2, date, win, item;
            bool comp;

            getline(ss, t1, ',');
            getline(ss, t2, ',');
            getline(ss, date, ',');
            getline(ss, item, ',');
            comp = (item == "1");
            getline(ss, win, ',');

            Match m(t1, t2, date);
            m.completed = comp;
            m.winner = win;
            matches.enqueue(m);
        }
        matchFile.close();
    }
}

void loadingScreen()
{
    clearScreen();
    setColor(COLOR_SUCCESS);
    cout << "\n\n\n\n\n";
    cout << "\t\t\tLOADING SYSTEM...\n";
    cout << "\t\t\t";
    for (int i = 0; i < 30; i++)
    {
        cout << char(219);
        Sleep(30);
    }
    cout << "\n";
    setColor(COLOR_DEFAULT);
}

void matchAnimation(string t1, string t2)
{
    clearScreen();
    setColor(COLOR_WARNING);
    cout << "\n\n\t\t\tMATCH DAY: " << t1 << " VS " << t2 << "\n\n";
    cout << "\t\t\tSIMULATING GAME";

    for (int i = 0; i < 5; i++)
    {
        cout << ".";
        Sleep(500);
    }
    cout << "\n\n\t\t\t[";
    for (int i = 0; i < 20; i++)
    {
        if (i % 2 == 0)
            setColor(COLOR_ERROR);
        else
            setColor(COLOR_SUCCESS);
        cout << "|";
        Sleep(100);
    }
    setColor(COLOR_WARNING);
    cout << "]\n";

    Sleep(500);
    setColor(COLOR_DEFAULT);
}

void seedData(TeamLinkedList &teams, MatchQueue &matches, LogStack &logs)
{
    if (teams.count() == 0)
    {

        teams.insertAtEnd(Team("Dragons", "Alice", Player("John", 22, "C"), Player("N/A", 0, "VC")));
        teams.insertAtEnd(Team("Tigers", "Bob", Player("Sam", 24, "C"), Player("N/A", 0, "VC")));
        teams.insertAtEnd(Team("Eagles", "Charlie", Player("Rick", 25, "C"), Player("N/A", 0, "VC")));
        teams.insertAtEnd(Team("Wolves", "Dave", Player("Zack", 23, "C"), Player("N/A", 0, "VC")));
        logs.push("System initialized with pre-loaded teams.");

        matches.enqueue(Match("Dragons", "Tigers", "15/10"));
        matches.enqueue(Match("Eagles", "Wolves", "20/10"));
        logs.push("Default matches scheduled.");
    }
}

int main()
{
    srand(time(0));

    TeamLinkedList teams;
    MatchQueue schedule;
    LogStack logs;

    loadingScreen();
    loadSystemState(teams, schedule);
    seedData(teams, schedule, logs);

    int choice;
    do
    {
        clearScreen();
        printHeader("TOURNAMENT MANAGEMENT SYSTEM");
        setColor(COLOR_MENU);
        cout << "1. Register New Team\n";
        cout << "2. Schedule Match\n";
        cout << "3. View Schedule (Queue)\n";
        cout << "4. Play/Simulate Next Match\n";
        cout << "5. Leaderboard (Sorted)\n";
        cout << "6. Activity Log (Stack)\n";
        cout << "7. Save & Exit\n";
        cout << "Enter your choice: ";
        setColor(COLOR_DEFAULT);

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice)
        {
        case 1:
        {
            Team t;
            cout << "Enter Team Name: ";
            cin >> t.teamName;
            cout << "Enter Owner Name: ";
            cin >> t.ownerName;
            cout << "Enter Captain Name: ";
            cin >> t.captain.name;
            t.captain.age = 25;

            t.viceCaptain.name = "N/A";
            t.viceCaptain.age = 0;

            teams.insertAtEnd(t);
            logs.push("Registered Team: " + t.teamName);
            setColor(COLOR_SUCCESS);
            cout << "Team Registered Successfully! (Vice Captain field auto-filled)\n";
            Sleep(1000);
            break;
        }
        case 2:
        {
            string t1, t2, date;
            int dateChoice;
            teams.display();
            cout << "Enter Team 1 Name: ";
            cin >> t1;
            cout << "Enter Team 2 Name: ";
            cin >> t2;

            cout << "\nChoose a Date:\n";
            for (int i = 0; i < NUM_DATES; i++)
            {
                cout << i + 1 << ". " << AVAILABLE_DATES[i] << endl;
            }
            cout << "Enter Date Choice number: ";
            cin >> dateChoice;

            if (dateChoice >= 1 && dateChoice <= NUM_DATES)
            {
                date = AVAILABLE_DATES[dateChoice - 1];
            }
            else
            {
                date = "TBD";
            }

            if (teams.search(t1) && teams.search(t2) && t1 != t2)
            {
                schedule.enqueue(Match(t1, t2, date));
                logs.push("Scheduled: " + t1 + " vs " + t2 + " on " + date);
                setColor(COLOR_SUCCESS);
                cout << "Match Scheduled!\n";
            }
            else
            {
                setColor(COLOR_ERROR);
                cout << "Error: Teams invalid or same team selected!\n";
            }
            system("pause");
            break;
        }
        case 3:
            schedule.showQueue();
            system("pause");
            break;
        case 4:
        {
            if (schedule.isEmpty())
            {
                cout << "No matches to update.\n";
                system("pause");
                break;
            }

            Match m = schedule.dequeue();

            Team *team1 = teams.search(m.team1);
            Team *team2 = teams.search(m.team2);

            if (!team1 || !team2)
            {
                setColor(COLOR_ERROR);
                cout << "\n\tError: one or both teams are not registered.\n";
                schedule.enqueue(m);
                logs.push("Could not simulate (missing team): " + m.team1 + " vs " + m.team2);
            }
            else
            {
                matchAnimation(m.team1, m.team2);

                team1->matchesPlayed++;
                team2->matchesPlayed++;

                int r = rand() % 100;
                int res;
                if (r < 45)
                    res = 1;
                else if (r < 90)
                    res = 2;
                else
                    res = 0;

                if (res == 1)
                {
                    team1->matchesWon++;
                    team1->points += 3;
                    team2->matchesLost++;
                    m.winner = m.team1;
                    setColor(COLOR_SUCCESS);
                    cout << "\n\n\tResult: " << m.team1 << " WINS!\n";
                    logs.push("Result: " + m.team1 + " beat " + m.team2);
                }
                else if (res == 2)
                {
                    team2->matchesWon++;
                    team2->points += 3;
                    team1->matchesLost++;
                    m.winner = m.team2;
                    setColor(COLOR_SUCCESS);
                    cout << "\n\n\tResult: " << m.team2 << " WINS!\n";
                    logs.push("Result: " + m.team2 + " beat " + m.team1);
                }
                else
                {
                    team1->points += 1;
                    team2->points += 1;
                    m.winner = "Draw";
                    setColor(COLOR_HEADER);
                    cout << "\n\n\tResult: DRAW!\n";
                    logs.push("Result: Draw between " + m.team1 + " and " + m.team2);
                }
                m.completed = true;
            }
            cout << "\n";
            system("pause");
            break;
        }
        case 5:
            teams.sortDataByPoints();
            teams.display();
            system("pause");
            break;
        case 6:
            logs.display();
            system("pause");
            break;
        case 7:
            saveSystemState(teams, schedule);
            cout << "Data saved. Exiting...\n";
            break;
        default:
            cout << "Invalid Choice.\n";
            Sleep(1000);
        }
    } while (choice != 7);
    return 0;
}
