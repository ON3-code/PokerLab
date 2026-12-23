
#include "card.h"
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    if(n < 2 || n > 10) {
        cerr << "Invalid player count";
        return 1;
    }

    vector<vector<Card>> hands(n);

    for(int i = 0; i < n; i++) {
        string a, b;
        cin >> a >> b;

        hands[i].push_back(parseCard(a));
        hands[i].push_back(parseCard(b));
    }

    int communityCount;
    cin >> communityCount;

    if(communityCount < 0 || communityCount > 5) {
        cerr << "Invalid community card count";
        return 1;
    }

    vector<Card> community;

    for(int i = 0; i < communityCount; i++) {
        string s;
        cin >> s;
        community.push_back(parseCard(s));
    }

    string mode;
    cin >> mode;

    vector<vector<double>> equity;

    if(mode == "quick") {
        equity = simulateMultiPlayerEquity(hands, community, 100000000);
    }
    else if(mode == "exact") {
        equity = exactMultiPlayerEquity(hands, community);
    }
    else {
        cerr << "Invalid mode";
        return 1;
    }

    cout << fixed << setprecision(4);
    cout << "{\"results\":[";

    for(int i = 0; i < n; i++) {
        if(i > 0) cout << ",";

        cout << "{\"win\":" << equity[i][0]
             << ",\"tie\":" << equity[i][1]
             << ",\"equity\":" << equity[i][2] << "}";
    }

    cout << "]}" << endl;

    return 0;
}
