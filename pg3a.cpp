#include <iostream>
#include <string>
#include <cstring>
#include <cctype>

using namespace std;

// word tags definition
string nouns[] = {"cat", "mat", "bat", "rat", "dad", "well"};
string verbs[] = {"sit", "sat", "run", "ran"};
string dets[] = {"a", "an", "the", "this"};
string adverb[] = {"quickly", "wisely", "very"};
string prep[] = {"on", "at", "in", "from", "is"};

// applying rules for taggers
void getTag(char word[], char tag[]) {
    int len = strlen(word);
    for (const string &noun : nouns) {
        if (strcmp(word, noun.c_str()) == 0) {
            strcpy(tag, "NN");
            return;
        }
    }
    for (const string &prp : prep) {
        if (strcmp(word, prp.c_str()) == 0) {
            strcpy(tag, "PRP");
            return;
        }
    }
    for (const string &verb : verbs) {
        if (strcmp(word, verb.c_str()) == 0) {
            strcpy(tag, "VB");
            return;
        }
    }
    for (const string &det : dets) {
        if (strcmp(word, det.c_str()) == 0) {
            strcpy(tag, "DET");
            return;
        }
    }
    for (const string &adv : adverb) {
        if (strcmp(word, adv.c_str()) == 0) {
            strcpy(tag, "JJ");
            return;
        }
    }

    if (len >= 3 && strcmp(&word[len - 3], "ing") == 0) {
        strcpy(tag, "VBG");
    } else if (len >= 2 && strcmp(&word[len - 2], "ed") == 0) {
        strcpy(tag, "VBD");
    } else if (len >= 1 && strcmp(&word[len - 1], "s") == 0) {
        strcpy(tag, "NNS");
    } else if (len >= 2 && strcmp(&word[len - 2], "ly") == 0) {
        strcpy(tag, "RB");
    } else if (len >= 4 && strcmp(&word[len - 4], "able") == 0) {
        strcpy(tag, "JJ");
    } else {
        strcpy(tag, "NN");
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    char sentence[] = "the cat is very fat sleeping on the mat";
    char taggedSentence[1000] = "";
    char word[50];
    char tag[10];
    char *token = strtok(sentence, " .");

    while (token != NULL) {
        strcpy(word, token);
        toLowerCase(word);
        getTag(word, tag);
        
        char taggedWord[60];
        sprintf(taggedWord, "%s/%s ", word, tag);
        
        if (strlen(taggedSentence) + strlen(taggedWord) < sizeof(taggedSentence)) {
            strcat(taggedSentence, taggedWord);
        } else {
            cout << "Tagged sentence exceeds buffer size." << endl;
            return 1;
        }
        token = strtok(NULL, " .");
    }

    cout << "Tagged Sentence:\n" << taggedSentence << endl;

    return 0;
}
