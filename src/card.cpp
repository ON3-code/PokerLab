#include "card.h"
#include <random>
Card parseCard(string s){
    Card c;
    string r = s.substr(0,s.size()-1);
    if (r=="A") {c.rank = 14;}
    else if(r=="K"){c.rank=13;}
    else if(r=="Q"){c.rank=12;}
    else if(r=="J"){c.rank=11;}
    else {c.rank = stoi(r);}
    c.suit = s.back();
    return c;
}
vector<Card> getCards(int n) {
    vector<Card> v;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        v.push_back(parseCard(s));
    }
    return v;
}
void printCards(vector<Card> v){
    for(int i=0;i<v.size();i++){
        if(v[i].rank==14){
            cout<<"A"<<" "<<v[i].suit<<endl;
        }
        else if(v[i].rank==13){
            cout<<"K"<<" "<<v[i].suit<<endl;
        }
        else if(v[i].rank==12){
            cout<<"Q"<<" "<<v[i].suit<<endl;
        }
        else if(v[i].rank==11){
            cout<<"J"<<" "<<v[i].suit<<endl;
        }
        else{
            cout<<v[i].rank<<" "<<v[i].suit<<endl;
        }
    }
}

vector<int> getFrequency(vector<Card> cards){
    vector<int>freq(15,0);
    for(int i=0;i<cards.size();i++){
        freq[cards[i].rank]++;
    }
    return freq;
}

int countPairs(vector<Card> cards){
    vector<int>freq = getFrequency(cards);
    int pairs = 0;
    for(int i=2;i<=14;i++){
        if(freq[i]==2){
            pairs++;
        }
    }
    return pairs;
}

int countThreeofKind(vector<Card>cards){
    vector<int>freq=getFrequency(cards);
    int count =0;
    for(int i=2;i<=14;i++){
        if(freq[i]==3){
            count++;
        }
    }
    return count;
}

int FourOfKind(vector<Card>cards){
    vector<int>freq=getFrequency(cards);
    int count4 =0;
    for(int i=2;i<=14;i++){
        if(freq[i]==4){
            count4++;
        }
    }
    return count4;
}

bool isFullHouse(vector<Card>cards){
    vector<int>freq=getFrequency(cards);
    int three = 0;
    bool pair = false;

    for(int i=2;i<=14;i++){
        if(freq[i]>=3){
            three++;
        }
        else if(freq[i]>=2){
            pair = true;
        }
    }

    if(three>=2){return true;}
    if(three==1 && pair){return true;}

    return false;
}

bool isStraight(vector<Card>cards){
    vector<int>freq=getFrequency(cards);
    int count =0;
    freq[1]=freq[14];

    for(int i=1;i<=14;i++){
        if(freq[i]>0){
            count++;

            if(count==5){
                return true;
            }
        }
        else{
            count = 0;
        }
    }

    return false;
}

bool isFlush(vector<Card>cards){
    int freq[256]={0};

    for(int i=0;i<cards.size();i++){
        freq[cards[i].suit]++;
    }

    for(int i=0;i<256;i++){
        if(freq[i]>=5){
            return true;
        }
    }

    return false;
}

bool isStraightFlush(vector<Card> cards){
    char suits[4]={'S','H','D','C'};

    for(int i=0;i<4;i++){
        vector<Card>samesuit;

        for(int j=0;j<cards.size();j++){
            if(cards[j].suit==suits[i]){
                samesuit.push_back(cards[j]);
            }
        }

        if(samesuit.size()>=5 && isStraight(samesuit)){
            return true;
        }
    }

    return false;
}

bool isRoyalFlush(vector<Card> cards){
    for(int i = 0; i < cards.size(); i++) {
        if(cards[i].rank == 10) {
            char s = cards[i].suit;

            bool j = false, q = false, k = false, a = false;

            for(int x = 0; x < cards.size(); x++) {
                if(cards[x].suit == s) {
                    if(cards[x].rank == 11) j = true;
                    if(cards[x].rank == 12) q = true;
                    if(cards[x].rank == 13) k = true;
                    if(cards[x].rank == 14) a = true;
                }
            }

            if(j && q && k && a) return true;
        }
    }

    return false;
}

int evaluateCards(vector<Card>cards){
    if(isRoyalFlush(cards)){return 10;}
    if(isStraightFlush(cards)){return 9;}
    if(FourOfKind(cards)){return 8;}
    if(isFullHouse(cards)){return 7;}
    if(isFlush(cards)){return 6;}
    if(isStraight(cards)){return 5;}
    if(countThreeofKind(cards)){return 4;}
    if(countPairs(cards)>=2){return 3;}
    if(countPairs(cards)==1){return 2;}

    return 1;
}


vector<int> getHandValue(vector<Card> cards){
    vector<int> freq = getFrequency(cards);
    vector<int> ans;

    char suits[4] = {'S','H','D','C'};

    for(int i=0;i<4;i++){
        bool ten=false,jack=false,queen=false,king=false,ace=false;

        for(int j=0;j<cards.size();j++){
            if(cards[j].suit==suits[i]){
                if(cards[j].rank==10) ten=true;
                if(cards[j].rank==11) jack=true;
                if(cards[j].rank==12) queen=true;
                if(cards[j].rank==13) king=true;
                if(cards[j].rank==14) ace=true;
            }
        }

        if(ten && jack && queen && king && ace){
            ans.push_back(10);
            ans.push_back(14);
            return ans;
        }
    }

    for(int i=0;i<4;i++){
        vector<int> ranks;

        for(int j=0;j<cards.size();j++){
            if(cards[j].suit==suits[i]){
                ranks.push_back(cards[j].rank);
            }
        }

        vector<int> suitFreq(15,0);

        for(int j=0;j<ranks.size();j++){
            suitFreq[ranks[j]]++;
        }

        suitFreq[1]=suitFreq[14];

        for(int j=14;j>=5;j--){
            bool straight=true;

            for(int k=0;k<5;k++){
                if(suitFreq[j-k]==0){
                    straight=false;
                    break;
                }
            }

            if(straight){
                ans.push_back(9);
                ans.push_back(j);
                return ans;
            }
        }
    }


    int fourRank = 0;

    for(int i=14;i>=2;i--){
        if(freq[i]==4){
            fourRank=i;
            break;
        }
    }

    if(fourRank!=0){
        ans.push_back(8);
        ans.push_back(fourRank);

        for(int i=14;i>=2;i--){
            if(i!=fourRank && freq[i]>0){
                ans.push_back(i);
                break;
            }
        }

        return ans;
    }

    int threeRank=0;
    int pairRank=0;

    for(int i=14;i>=2;i--){
        if(freq[i]>=3){
            if(threeRank==0){
                threeRank=i;
            }
            else if(pairRank==0){
                pairRank=i;
            }
        }
        else if(freq[i]>=2 && pairRank==0){
            pairRank=i;
        }
    }

    if(threeRank!=0 && pairRank!=0){
        ans.push_back(7);
        ans.push_back(threeRank);
        ans.push_back(pairRank);
        return ans;
    }

    int suitCount[256]={0};

    for(int i=0;i<cards.size();i++){
        suitCount[cards[i].suit]++;
    }

    for(int i=0;i<256;i++){
        if(suitCount[i]>=5){
            ans.push_back(6);

            vector<int> flushRanks;

            for(int j=0;j<cards.size();j++){
                if(cards[j].suit==i){
                    flushRanks.push_back(cards[j].rank);
                }
            }

            sort(flushRanks.rbegin(),flushRanks.rend());

            for(int j=0;j<5;j++){
                ans.push_back(flushRanks[j]);
            }

            return ans;
        }
    }

    freq[1]=freq[14];

    for(int i=14;i>=5;i--){
        bool straight=true;

        for(int j=0;j<5;j++){
            if(freq[i-j]==0){
                straight=false;
                break;
            }
        }

        if(straight){
            ans.push_back(5);
            ans.push_back(i);
            return ans;
        }
    }

    if(threeRank!=0){
        ans.push_back(4);
        ans.push_back(threeRank);

        int count=0;

        for(int i=14;i>=2;i--){
            if(i!=threeRank && freq[i]>0){
                ans.push_back(i);
                count++;

                if(count==2) break;
            }
        }

        return ans;
    }

    // Two Pair / One Pair
    vector<int> pairs;

    for(int i=14;i>=2;i--){
        if(freq[i]>=2){
            pairs.push_back(i);
        }
    }

    if(pairs.size()>=2){
        ans.push_back(3);
        ans.push_back(pairs[0]);
        ans.push_back(pairs[1]);

        for(int i=14;i>=2;i--){
            if(i!=pairs[0] && i!=pairs[1] && freq[i]>0){
                ans.push_back(i);
                break;
            }
        }

        return ans;
    }

    if(pairs.size()==1){
        ans.push_back(2);
        ans.push_back(pairs[0]);

        int count=0;

        for(int i=14;i>=2;i--){
            if(i!=pairs[0] && freq[i]>0){
                ans.push_back(i);
                count++;

                if(count==3) break;
            }
        }

        return ans;
    }

   
    ans.push_back(1);

    int count=0;

    for(int i=14;i>=2;i--){
        if(freq[i]>0){
            ans.push_back(i);
            count++;

            if(count==5) break;
        }
    }

    return ans;
}
int compareHands(const vector<int>& hand1, const vector<int>& hand2){

    int n = max(hand1.size(), hand2.size());

    for(int i = 0; i < n; i++){

        int a = (i < hand1.size()) ? hand1[i] : 0;
        int b = (i < hand2.size()) ? hand2[i] : 0;

        if(a > b){
            return 1;
        }
        else if(a < b){
            return -1;
        }
    }

    return 0;
}
string getHandName(int value){
    if(value==10){return "Royal Flush";};
    if(value==9){return "Straight Flush";};
    if(value==8){return "Four Of A Kind";};
    if(value==7){return "Full House";};
    if(value==6){return "Flush";};
    if(value==5){return "Straight";};
    if(value==4){return "Trips";};
    if(value==3){return "Two Pair";};
    if(value==2){return "Pair";};
    return "High Card";
}
vector<Card> getRemainingDeck(vector<Card> p1, vector<Card> p2, vector<Card> community){
    vector<Card>deck;
    char suits[4]={'C','H','S','D'};
     for(int i=2;i<=14;i++){
        for(int j=0;j<4;j++){
            Card c;
            c.rank=i;
            c.suit=suits[j];
            deck.push_back(c);
        }
    }

    vector<Card> used = p1;

    for(int i=0;i<p2.size();i++){
        used.push_back(p2[i]);
    }

    for(int i=0;i<community.size();i++){
        used.push_back(community[i]);
    }

    vector<Card> remaining;

    for(int i=0;i<deck.size();i++){
        bool found=false;

        for(int j=0;j<used.size();j++){
            if(deck[i].rank==used[j].rank && deck[i].suit==used[j].suit){
                found=true;
                break;
            }
        }

        if(!found){
            remaining.push_back(deck[i]);
        }
    }

    return remaining;
}
vector<double>simulateEquity(vector<Card>p1,vector<Card>p2,vector<Card>community,int trials){
    vector<Card>remaining = getRemainingDeck(p1,p2,community);
    int wins1=0;int wins2=0;int ties=0;
    random_device rd;mt19937 rng(rd());
    int missing = 5-community.size();
    for(int i=0;i<trials;i++){
        shuffle(remaining.begin(),remaining.end(),rng);
        vector<Card>board=community;
        for(int j=0;j<missing;j++){
            board.push_back(remaining[j]);
        }
        vector<Card>hand1 =p1; 
        vector<Card>hand2 =p2;
        for(int j=0;j<board.size();j++){
            hand1.push_back(board[j]);
            hand2.push_back(board[j]);
        }

        vector<int> value1 = getHandValue(hand1);
        vector<int> value2 = getHandValue(hand2);

        int result = compareHands(value1, value2);

        if(result==1){
            wins1++;
        }
        else if(result==-1){
            wins2++;
        }
        else{
            ties++;
        }
    }

    return {
        (double)wins1*100/trials,
        (double)wins2*100/trials,
        (double)ties*100/trials
    };
}
void generateCombinations(vector<Card> &deck,vector<Card>& current,int start,int needed,vector<vector<Card>>& combinations){
    if(needed==0){
        combinations.push_back(current);return;
    }
    for(int i=start;i<=deck.size()-needed;i++){
        current.push_back(deck[i]);
        generateCombinations(deck,current,i+1,needed-1,combinations);
        current.pop_back();
    }
}
void evaluateCombinations(vector<Card>& p1, vector<Card>& p2,
                          vector<Card>& community, vector<Card>& remaining,
                          vector<Card>& current, vector<Card>& hand1,
                          vector<Card>& hand2, int start, int needed,
                          int& wins1, int& wins2, int& ties){

    if(needed==0){
        for(int i=0;i<current.size();i++){
            hand1.push_back(current[i]);
            hand2.push_back(current[i]);
        }
        vector<int> value1 = getHandValue(hand1);
        vector<int> value2 = getHandValue(hand2);
        int result = compareHands(value1,value2);
        if(result==1) wins1++;
        else if(result==-1) wins2++;
        else ties++;

        for(int i=0;i<current.size();i++){
            hand1.pop_back();
            hand2.pop_back();
        }

        return;
    }

    for(int i=start;i<=remaining.size()-needed;i++){

        current.push_back(remaining[i]);

        evaluateCombinations(p1,p2,community,remaining,current,
                             hand1,hand2,i+1,needed-1,
                             wins1,wins2,ties);

        current.pop_back();
    }
}

vector<double> exactEquity(vector<Card> p1, vector<Card> p2,
                           vector<Card> community){

    vector<Card> current;
vector<Card> remaining = getRemainingDeck(p1,p2,community);
vector<Card> hand1 = p1;
vector<Card> hand2 = p2;

for(int i=0;i<community.size();i++){
    hand1.push_back(community[i]);
    hand2.push_back(community[i]);
}

hand1.reserve(7);
hand2.reserve(7);

int wins1=0;
int wins2=0;
int ties=0;

int needed = 5-community.size();

evaluateCombinations(p1,p2,community,remaining,current,
                     hand1,hand2,0,needed,wins1,wins2,ties);

    int total = wins1+wins2+ties;
    cout << "Total combinations: " << total << endl;

    return {
        (double)wins1*100/total,
        (double)wins2*100/total,
        (double)ties*100/total
    };
}
vector<int> compareMultipleHands(vector<vector<Card>> hands,
                                 vector<Card> community) {

    vector<int> values;

    for(int i = 0; i < hands.size(); i++) {

        vector<Card> hand = hands[i];

        for(int j = 0; j < community.size(); j++) {
            hand.push_back(community[j]);
        }

        vector<int> value = getHandValue(hand);

        if(i == 0) {
            values = value;
        }
    }

    int bestPlayer = 0;
    vector<Card> firstHand = hands[0];

for(int j = 0; j < community.size(); j++) {
    firstHand.push_back(community[j]);
}

vector<int> bestValue = getHandValue(firstHand);

    for(int i = 0; i < hands.size(); i++) {

        vector<Card> hand = hands[i];

        for(int j = 0; j < community.size(); j++) {
            hand.push_back(community[j]);
        }

        vector<int> value = getHandValue(hand);

        if(compareHands(value, bestValue) == 1) {
            bestValue = value;
            bestPlayer = i;
        }
    }

    vector<int> winners;

    for(int i = 0; i < hands.size(); i++) {

        vector<Card> hand = hands[i];

        for(int j = 0; j < community.size(); j++) {
            hand.push_back(community[j]);
        }

        vector<int> value = getHandValue(hand);

        if(compareHands(value, bestValue) == 0) {
            winners.push_back(i);
        }
    }

    return winners;
}

vector<vector<double>> exactMultiPlayerEquity(
    vector<vector<Card>> hands,
    vector<Card> community
) {

    vector<Card> deck;
    char suits[4] = {'C', 'H', 'S', 'D'};

    for(int i = 2; i <= 14; i++) {
        for(int j = 0; j < 4; j++) {
            deck.push_back({i, suits[j]});
        }
    }

    vector<Card> used = community;

    for(int i = 0; i < hands.size(); i++) {
        for(int j = 0; j < hands[i].size(); j++) {
            used.push_back(hands[i][j]);
        }
    }

    vector<Card> remaining;

    for(int i = 0; i < deck.size(); i++) {

        bool found = false;

        for(int j = 0; j < used.size(); j++) {
            if(deck[i].rank == used[j].rank &&
               deck[i].suit == used[j].suit) {
                found = true;
                break;
            }
        }

        if(!found) {
            remaining.push_back(deck[i]);
        }
    }

    vector<int> wins(hands.size(), 0);
    vector<int> tieCounts(hands.size(), 0);
    vector<double> equityPoints(hands.size(), 0);

    int totalBoards = 0;
    int needed = 5 - community.size();

    vector<Card> current;

    function<void(int, int)> generate = [&](int start, int needed) {

        if(needed == 0) {

            totalBoards++;

            if(totalBoards % 100 == 0) {
                cerr << "Completed boards: " << totalBoards << endl;
            }

            vector<int> bestValue;
            vector<int> winners;

            for(int i = 0; i < hands.size(); i++) {

                vector<Card> hand = hands[i];

                for(int j = 0; j < community.size(); j++) {
                    hand.push_back(community[j]);
                }

                for(int j = 0; j < current.size(); j++) {
                    hand.push_back(current[j]);
                }

                vector<int> value = getHandValue(hand);

                if(i == 0 || compareHands(value, bestValue) == 1) {
                    bestValue = value;
                    winners.clear();
                    winners.push_back(i);
                }
                else if(compareHands(value, bestValue) == 0) {
                    winners.push_back(i);
                }
            }

            if(winners.size() == 1) {
                wins[winners[0]]++;
                equityPoints[winners[0]] += 1.0;
            }
            else {
                for(int i = 0; i < winners.size(); i++) {
                    tieCounts[winners[i]]++;
                    equityPoints[winners[i]] += 1.0 / winners.size();
                }
            }

            return;
        }

        for(int i = start; i <= (int)remaining.size() - needed; i++) {

            current.push_back(remaining[i]);

            generate(i + 1, needed - 1);

            current.pop_back();
        }
    };

    cerr << "Starting calculation..." << endl;
    cerr << "Remaining cards: " << remaining.size() << endl;
    cerr << "Cards needed: " << needed << endl;

    generate(0, needed);

    cerr << "Calculation completed!" << endl;
    cerr << "Total boards: " << totalBoards << endl;

    if(totalBoards == 0) {
        return {};
    }

    vector<vector<double>> result;

    for(int i = 0; i < hands.size(); i++) {

        result.push_back({
            (double)wins[i] * 100 / totalBoards,
            (double)tieCounts[i] * 100 / totalBoards,
            equityPoints[i] * 100 / totalBoards
        });
    }

    return result;
}
vector<vector<double>> simulateMultiPlayerEquity(
    vector<vector<Card>> hands,
    vector<Card> community,
    int trials
) {
    int n = hands.size();

    vector<int> wins(n, 0);
    vector<int> ties(n, 0);
    vector<double> equity(n, 0);

    vector<Card> remaining;

    for(int rank = 2; rank <= 14; rank++) {
        for(char suit : {'S', 'H', 'D', 'C'}) {
            Card c = {rank, suit};
            bool used = false;

            for(auto hand : hands) {
                for(auto card : hand) {
                    if(card.rank == c.rank && card.suit == c.suit)
                        used = true;
                }
            }

            for(auto card : community) {
                if(card.rank == c.rank && card.suit == c.suit)
                    used = true;
            }

            if(!used)
                remaining.push_back(c);
        }
    }

    mt19937 rng(random_device{}());

    for(int t = 0; t < trials; t++) {

        shuffle(remaining.begin(), remaining.end(), rng);

        vector<Card> board = community;

        int needed = 5 - board.size();

        for(int i = 0; i < needed; i++)
            board.push_back(remaining[i]);

        vector<int> winners;
        vector<vector<int>> values;

        for(int i = 0; i < n; i++) {

            vector<Card> fullHand = hands[i];

            for(auto c : board)
                fullHand.push_back(c);

            values.push_back(getHandValue(fullHand));
        }

        for(int i = 0; i < n; i++) {
            if(winners.empty()) {
                winners.push_back(i);
            }
            else {
                int result = compareHands(values[i], values[winners[0]]);

                if(result > 0) {
                    winners.clear();
                    winners.push_back(i);
                }
                else if(result == 0) {
                    winners.push_back(i);
                }
            }
        }

        if(winners.size() == 1) {
            wins[winners[0]]++;
            equity[winners[0]]++;
        }
        else {
            for(int w : winners) {
                ties[w]++;
                equity[w] += 1.0 / winners.size();
            }
        }
    }

    vector<vector<double>> result(n, vector<double>(3));

    for(int i = 0; i < n; i++) {
        result[i][0] = 100.0 * wins[i] / trials;
        result[i][1] = 100.0 * ties[i] / trials;
        result[i][2] = 100.0 * equity[i] / trials;
    }

    return result;
}
vector<Card> getOuts(vector<vector<Card>> hands, vector<Card> community, int playerIndex) {

    if(playerIndex < 0 || playerIndex >= hands.size()) {
        return {};
    }

    if(community.size() != 3 && community.size() != 4) {
        return {};
    }

    vector<Card> deck;
    char suits[4] = {'S', 'H', 'D', 'C'};

    for(int rank = 2; rank <= 14; rank++) {
        for(int j = 0; j < 4; j++) {

            Card c = {rank, suits[j]};
            bool used = false;

            for(auto hand : hands) {
                for(auto card : hand) {
                    if(card.rank == c.rank && card.suit == c.suit) {
                        used = true;
                    }
                }
            }

            for(auto card : community) {
                if(card.rank == c.rank && card.suit == c.suit) {
                    used = true;
                }
            }

            if(!used) {
                deck.push_back(c);
            }
        }
    }

    vector<Card> outs;

    for(auto candidate : deck) {

        vector<Card> board = community;
        board.push_back(candidate);

        vector<int> bestValue;
        vector<int> winners;

        for(int i = 0; i < hands.size(); i++) {

            vector<Card> fullHand = hands[i];

            for(auto card : board) {
                fullHand.push_back(card);
            }

            vector<int> value = getHandValue(fullHand);

            if(i == 0 || compareHands(value, bestValue) > 0) {
                bestValue = value;
                winners.clear();
                winners.push_back(i);
            }
            else if(compareHands(value, bestValue) == 0) {
                winners.push_back(i);
            }
        }

        if(winners.size() == 1 && winners[0] == playerIndex) {
            outs.push_back(candidate);
        }
    }

    return outs;
}