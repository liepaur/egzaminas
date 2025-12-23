#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <regex>
#include <sstream>
#include <algorithm>
#include <set>

using namespace std;

string normalizeWord(string word) {
    word.erase(remove_if(word.begin(), word.end(),
                             [](char c) { return !isalpha(c); }),
               word.end());
    transform(word.begin(), word.end(), word.begin(), ::tolower);
    return word;
}

int main() {
    ifstream in("tekstas.txt");
    ofstream out("rezultatai.txt");
    if (!in) {
        cerr << "Nepavyko atidaryti failo." << endl;
        return 1;
    }

    map<string, int> wordCount;
    map<string, set<int>> wordLines;
    set<string> urls;
    
    regex urlRegex(R"((https?:\/\/[^\s]+)|(www\.[^\s]+)|(\b[a-zA-Z0-9-]+\.(lt|com|org|xyz)))");

    string line;
    int lineNumber = 0;

    while(getline(in, line)) {
        lineNumber++;

        sregex_iterator it(line.begin(), line.end(), urlRegex);
        sregex_iterator end;
        while(it != end) {
            urls.insert(it->str());
            ++it;
        }

        stringstream ss(line);
        string word;

        while (ss >> word) {
            word = normalizeWord(word);
            if (word.empty()) continue;

            wordCount[word]++;
            wordLines[word].insert(lineNumber);
        }
    }

    out << "Žodžiai, pasikartoję daugiau nei vieną kartą:\n";
    for (const auto& [word, count] : wordCount) {
        if (count > 1) {
            out << word << ": " << count << " kartus, eilutėse: ";
            for (const auto& lineNum : wordLines[word]) {
                out << lineNum << " ";
            }
            out << "\n";
        }
    }

    out << "\nRasti URL adresai:\n";
    for (const auto& url : urls) {
        out << url << "\n";
    }

    in.close();
    out.close();
}
