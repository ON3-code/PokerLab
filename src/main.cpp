
#include "card.h"
#include <bits/stdc++.h>
using namespace std;

string cardToString(Card c) {
    string rank;

    if(c.rank == 14) rank = "A";
    else if(c.rank == 13) rank = "K";
    else if(c.rank == 12) rank = "Q";
    else if(c.rank == 11) rank = "J";
    else rank = to_string(c.rank);

    return rank + c.suit;
}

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
        equity = simulateMultiPlayerEquity(hands, community, 100000);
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

        vector<Card> outs = getOuts(hands, community, i);

        cout << "{\"win\":" << equity[i][0]
             << ",\"tie\":" << equity[i][1]
             << ",\"equity\":" << equity[i][2]
             << ",\"outsCount\":" << outs.size()
             << ",\"outs\":[";

        for(int j = 0; j < outs.size(); j++) {
            if(j > 0) cout << ",";
            cout << "\"" << cardToString(outs[j]) << "\"";
        }

        cout << "]}";
    }

    cout << "]}" << endl;

    return 0;
}
