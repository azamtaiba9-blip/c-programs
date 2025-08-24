#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <set>
using namespace std;

// Convert decimal to binary (with fixed length)
string decToBin(int n, int bits) {
    string bin = "";
    for (int i = bits - 1; i >= 0; i--) {
        bin += (n & (1 << i)) ? '1' : '0';
    }
    return bin;
}

// Check if two binary strings differ by only one bit
bool oneBitDiff(const string &a, const string &b, string &res) {
    int diff = 0;
    res = a;
    for (int i = 0; i < a.size(); i++) {
        if (a[i] != b[i]) {
            diff++;
            res[i] = '-';  // replace differing bit with '-'
        }
    }
    return (diff == 1);
}

// Convert binary implicant to variable expression
string binToExpression(const string &bin) {
    string expr = "";
    char var = 'a';
    for (int i = 0; i < bin.size(); i++) {
        if (bin[i] == '0') {
            expr += string(1, var) + "'";  // complemented variable
        } else if (bin[i] == '1') {
            expr += var;  // normal variable
        }
        // '-' means don't include the variable
        var++;
    }
    return expr;
}

// Perform one round of combining implicants
vector<string> combineTerms(const vector<string> &terms, vector<bool> &used) {
    vector<string> newTerms;
    used.assign(terms.size(), false);

    for (int i = 0; i < terms.size(); i++) {
        for (int j = i + 1; j < terms.size(); j++) {
            string res;
            if (oneBitDiff(terms[i], terms[j], res)) {
                newTerms.push_back(res);
                used[i] = used[j] = true;
            }
        }
    }

    // Remove duplicates
    sort(newTerms.begin(), newTerms.end());
    newTerms.erase(unique(newTerms.begin(), newTerms.end()), newTerms.end());

    return newTerms;
}

int main() {
    int n, vars;
    cout << "Enter number of variables: ";
    cin >> vars;
    cout << "Enter number of minterms: ";
    cin >> n;

    vector<int> minterms(n);
    cout << "Enter minterms:\n";
    for (int i = 0; i < n; i++) cin >> minterms[i];

    // Step 1: Convert minterms to binary
    vector<string> terms;
    for (int m : minterms) {
        terms.push_back(decToBin(m, vars));
    }

    cout << "\nMinterms in binary:\n";
    for (int i = 0; i < n; i++) {
        cout << minterms[i] << " -> " << terms[i] << endl;
    }

    // Step 2: Iteratively combine terms
    set<string> primeImplicants;
    vector<string> current = terms;
    while (!current.empty()) {
        vector<bool> used(current.size(), false);
        vector<string> next = combineTerms(current, used);

        // Save unused terms as prime implicants
        for (int i = 0; i < current.size(); i++) {
            if (!used[i]) {
                primeImplicants.insert(current[i]);
            }
        }

        current = next;
    }

    // Step 3: Print final prime implicants
    cout << "\nPrime Implicants (in binary and variable form):\n";
    for (auto &pi : primeImplicants) {
        cout << pi << " -> " << binToExpression(pi) << endl;
    }

    return 0;
}
