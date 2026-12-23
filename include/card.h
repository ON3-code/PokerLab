#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Card {
    int rank;
    char suit;
};

Card parseCard(string s);
vector<Card> getCards(int n);
void printCards(vector<Card> v);
int evaluateHand(vector<Card> cards);   
vector<int> getFrequency(vector<Card> cards);
int countPairs(vector<Card> cards);
int countThreeofKind(vector<Card>cards);
int FourOfKind(vector<Card>cards);
bool isFullHouse(vector<Card>cards);
bool isStraight(vector<Card>cards);
bool isFlush(vector<Card>cards);
bool isStraightFlush(vector<Card> cards);
bool isRoyalFlush(vector<Card> cards);
int evaluateCards(vector<Card>cards);
vector<int> getHandValue(vector<Card> cards);
int compareHands(const vector<int>& hand1, const vector<int>& hand2);
string getHandName(int value);
vector<Card> getRemainingDeck(vector<Card> p1, vector<Card> p2, vector<Card> community);
vector<double>simulateEquity(vector<Card>p1,vector<Card>p2,vector<Card>community,int trials);
void generateCombinations(vector<Card> &deck,vector<Card>& current,int start,int needed,vector<vector<Card>>& combinations);
vector<double> exactEquity(vector<Card> p1, vector<Card> p2, vector<Card> community);
void evaluateCombinations(vector<Card>& p1, vector<Card>& p2,
                          vector<Card>& community, vector<Card>& remaining,
                          vector<Card>& current, vector<Card>& hand1,
                          vector<Card>& hand2, int start, int needed,
                          int& wins1, int& wins2, int& ties);
vector<int> compareMultipleHands(vector<vector<Card>> hands,
                                 vector<Card> community);
vector<vector<double>> exactMultiPlayerEquity(
    vector<vector<Card>> hands,
    vector<Card> community
);
vector<vector<double>> simulateMultiPlayerEquity(
    vector<vector<Card>> hands,
    vector<Card> community,
    int trials
);
vector<Card> getOuts(vector<vector<Card>> hands, vector<Card> community, int playerIndex);
