#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <map>

using namespace std;

int main() {
    string corpus[10], test;
    int count;
    float probability = 1.0;

    cout << "Enter the number of sentences in the corpus: ";
    cin >> count;
    cin.ignore();

    cout << "Enter the sentences for the corpus:" << endl;
    for (int i = 0; i < count; i++) {
        cout << "Sentence " << i + 1 << ": ";
        getline(cin, corpus[i]);
        corpus[i] = "<s> " + corpus[i] + " </s>";
    }

    cout << "Enter the test sentence: ";
    getline(cin, test);
    stringstream test_ss("<s> " + test + " </s>");

    string word;
    vector<string> test_words;
    while (test_ss >> word) test_words.push_back(word);

    map<string, int> unigram;
    map<pair<string, string>, int> bigram;

    for (int i = 0; i < count; i++) {
        stringstream ss(corpus[i]);
        string prev_word, current_word;
        if (ss >> prev_word) {
            unigram[prev_word]++;
            while (ss >> current_word) {
                unigram[current_word]++;
                bigram[{prev_word, current_word}]++;
                prev_word = current_word;
            }
        }
    }

    cout << "\nUnigram:" << endl;
    for (const auto& w : test_words) {
        if (unigram.find(w) != unigram.end())
            cout << w << ": " << unigram[w] << endl;
    }

    cout << "\nBigram:" << endl;
    for (int i = 0; i < test_words.size() - 1; i++) {
        pair<string, string> current_bigram = {test_words[i], test_words[i + 1]};
        if (bigram.find(current_bigram) != bigram.end())
            cout << "(" << current_bigram.first << ", " << current_bigram.second << "): " << bigram[current_bigram] << endl;
    }

    for (int i = 0; i < test_words.size() - 1; i++) {
        if (bigram.find({test_words[i], test_words[i + 1]}) != bigram.end()) {
            probability *= (float)bigram[{test_words[i], test_words[i + 1]}] / unigram[test_words[i]];
        } else {
            probability = 0;
        }
    }

    cout << "\nProbability: " << probability << endl;

    return 0;
}
