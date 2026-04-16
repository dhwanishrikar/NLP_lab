#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
using namespace std;

int main() {
    int count;
    cout << "Enter the number of sentences in the corpus: ";
    cin >> count;
    cin.ignore();

    vector<string> corpus(count);
    cout << "Enter the sentences for the corpus:" << endl;
    for (int i = 0; i < count; i++) {
        cout << "Sentence " << i + 1 << ": ";
        getline(cin, corpus[i]);
    }

    cout << "Enter the test sentence: ";
    string test;
    getline(cin, test);

    stringstream test_ss(test);
    vector<string> test_words;
    string word;
    while (test_ss >> word) test_words.push_back(word);

    map<string, int> unigram;
    map<pair<string, string>, int> bigram;

    for (const auto& sentence : corpus) {
        stringstream ss(sentence);
        string prev_word;
        if (ss >> prev_word) {
            unigram[prev_word]++; 
            string current_word;
            while (ss >> current_word) {
                unigram[current_word]++;
                bigram[{prev_word, current_word}]++;
                prev_word = current_word;
            }
        }
    }

    int vocab_size = unigram.size();

    cout << "\nUnigram Counts:" << endl;
    for (const auto& entry : unigram) {
        cout << entry.first << ": " << entry.second << endl;
    }

    cout << "\nBigram Counts:" << endl;
    for (const auto& entry : bigram) {
        cout << "(" << entry.first.first << ", " << entry.first.second << "): " << entry.second << endl;
    }

    float probability = 1.0;
    cout << "\nBigram Probabilities:" << endl;
    for (size_t i = 0; i < test_words.size() - 1; i++) {
        string w1 = test_words[i];
        string w2 = test_words[i + 1];
        int bigram_count = bigram[{w1, w2}];
        int unigram_count = unigram[w1];
        
        // Laplace Smoothing formula
        float bigram_probability = (float)(bigram_count + 1) / (unigram_count + vocab_size);
        probability *= bigram_probability;
        cout << "(" << w1 << ", " << w2 << "): " << bigram_probability << endl;
    }

    cout << "\nOverall Probability: " << probability << endl;
    return 0;
}
