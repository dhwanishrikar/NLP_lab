#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>

using namespace std;

typedef unordered_map<string, int> StringIntMap;
typedef vector<pair<string, string>> TaggedSentence;

struct NaiveBayesModel {
    StringIntMap tagCounts;
    unordered_map<string, StringIntMap> wordTagCounts;
    int totalTags = 0; // Fixed: Added initialization
};

void trainNaiveBayes(NaiveBayesModel& model, const vector<TaggedSentence>& taggedSentences) {
    model.totalTags = 0;
    for (const auto& sentence : taggedSentences) {
        for (const auto& wordTagPair : sentence) {
            const string& word = wordTagPair.first;
            const string& tag = wordTagPair.second;
            model.tagCounts[tag]++;
            model.wordTagCounts[tag][word]++;
            model.totalTags++;
        }
    }
}

vector<string> tagSentenceNaiveBayes(const NaiveBayesModel& model, const vector<string>& sentence) {
    vector<string> tags(sentence.size());
    for (size_t i = 0; i < sentence.size(); ++i) {
        const string& word = sentence[i];
        double maxProb = -1.0;
        string bestTag = ""; // Fixed: Initialized
        for (const auto& tagCount : model.tagCounts) {
            const string& tag = tagCount.first;
            int wordCount = 0;
            auto tagIt = model.wordTagCounts.find(tag);
            if (tagIt != model.wordTagCounts.end()) {
                auto wordIt = tagIt->second.find(word);
                if (wordIt != tagIt->second.end()) {
                    wordCount = wordIt->second;
                }
            }
            
            // Laplacian smoothing
            double wordGivenTagProb = static_cast<double>(wordCount + 1) / 
                                      (tagCount.second + model.wordTagCounts.at(tag).size());
            double tagProb = static_cast<double>(tagCount.second) / model.totalTags;
            double prob = wordGivenTagProb * tagProb;
            
            if (prob > maxProb) {
                maxProb = prob;
                bestTag = tag;
            }
        }
        tags[i] = bestTag;
    }
    return tags;
}

int main() {
    vector<TaggedSentence> taggedSentences = {
        {{"John", "NNP"}, {"saw", "VBD"}, {"the", "DT"}, {"dog", "NN"}},
        {{"Mary", "NNP"}, {"walked", "VBD"}, {"to", "TO"}, {"the", "DT"}, {"park", "NN"}}
    };

    NaiveBayesModel model;
    trainNaiveBayes(model, taggedSentences);

    vector<string> sentence = {"John", "walked", "to", "the", "park"};
    vector<string> tags = tagSentenceNaiveBayes(model, sentence);

    for (size_t i = 0; i < sentence.size(); ++i) {
        cout << sentence[i] << "/" << tags[i] << " ";
    }
    cout << endl;

    return 0;
}
