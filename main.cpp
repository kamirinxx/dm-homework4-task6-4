#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

using Clause = vector<int>;

bool Contains(const Clause& clause, int literal) {
    return find(clause.begin(), clause.end(), literal)
           != clause.end();
}

void SortClause(Clause& clause) {
    sort(clause.begin(), clause.end());
    clause.erase(
        unique(clause.begin(), clause.end()),
        clause.end()
    );
}

bool ReadClause(Clause& clause, int n) {
    int x;

    while (cin >> x) {
        if (x == 0) {
            SortClause(clause);
            return true;
        }

        if (x < -n || x > n) {
            return false;
        }

        clause.push_back(x);
    }

    return false;
}

string PrintClause(const Clause& clause) {
    if (clause.empty()) {
        return "EMPTY";
    }

    string result = "(";

    for (int i = 0; i < (int)clause.size(); i++) {
        int x = clause[i];

        if (i > 0) {
            result += " v ";
        }

        int number = abs(x);
        string name = string(1, char('A' + number - 1));

        if (x < 0) {
            result += "~";
        }

        result += name;
    }

    result += ")";
    return result;
}

bool Resolve(const Clause& first,
             const Clause& second,
             int variable,
             Clause& result) {

    bool firstCase =
        Contains(first, variable) &&
        Contains(second, -variable);

    bool secondCase =
        Contains(first, -variable) &&
        Contains(second, variable);

    if (firstCase == secondCase) {
        return false;
    }

    int removeFirst = firstCase ? variable : -variable;
    int removeSecond = -removeFirst;

    for (int x : first) {
        if (x != removeFirst) {
            result.push_back(x);
        }
    }

    for (int x : second) {
        if (x != removeSecond) {
            result.push_back(x);
        }
    }

    SortClause(result);
    return true;
}

int main() {
    int n, m;

    cin >> n >> m;

    if (!cin || n <= 0 || m < 0) {
        cout << "Wrong input\n";
        return 1;
    }

    vector<Clause> clauses(1);

    for (int i = 0; i < m; i++) {
        Clause clause;

        if (!ReadClause(clause, n)) {
            cout << "Wrong clause\n";
            return 1;
        }

        clauses.push_back(clause);
    }

    int steps;
    cin >> steps;

    if (!cin || steps <= 0) {
        cout << "Wrong number of steps\n";
        return 1;
    }

    for (int i = 0; i < steps; i++) {
        int p1, p2, variable;

        if (!(cin >> p1 >> p2 >> variable)) {
            cout << "Wrong step input\n";
            return 1;
        }

        Clause expected;

        if (!ReadClause(expected, n)) {
            cout << "Wrong resolvent\n";
            return 1;
        }

        if (p1 <= 0 || p2 <= 0 ||
            p1 >= (int)clauses.size() ||
            p2 >= (int)clauses.size()) {

            cout << "Wrong parent numbers\n";
            return 1;
        }

        if (variable <= 0 || variable > n) {
            cout << "Wrong resolution variable\n";
            return 1;
        }

        Clause result;

        if (!Resolve(clauses[p1], clauses[p2],
                     variable, result)) {

            cout << "Resolution is impossible at step "
                 << i + 1 << "\n";
            return 1;
        }

        if (result != expected) {
            cout << "Wrong resolvent at step "
                 << i + 1 << "\n";

            cout << "Expected: " << PrintClause(result) << "\n";
            cout << "Received: " << PrintClause(expected) << "\n";

            return 1;
        }

        clauses.push_back(result);

        cout << "C" << clauses.size() - 1
             << " = " << PrintClause(result)
             << " OK\n";
    }

    if (!clauses.back().empty()) {
        cout << "The last clause is not empty\n";
        return 1;
    }

    cout << "\nProof is correct!\n";
    cout << "Empty clause was obtained.\n";

    return 0;
}
