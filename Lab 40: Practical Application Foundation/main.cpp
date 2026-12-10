#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class CodonRecord {
    // Stuff
};

string getCodon();
string getAminoAcid();
string getMitochondrialAminoAcid();
char getOneLetterCode();
string getSideChainClass();
double getHydropathyIndex();
double getCodonUsageFreq();
int getPathogenicityWeight();
void setPathogenicityWeight(int weight);
void printSummary();
string toUpperRNA(const string& input);
int loadCodonDatabase(const string& filesname, unordered_map<string, CodonRecord>& codonTable,
                      unordered_map<char, vector<string>>& reverseTable);
void lookupCodon(const unordered_map<string, CodonRecord>& codonTable);
void lookupSynonymousCodons(unordered_map<char, vector<string>>& reverseTable, unordered_map<string, CodonRecord>& codonTable);
void translateOpenReadingFrame(const std::unordered_map<std::string, CodonRecord>& codonTable);
void printMenu();

int main() {
    return 0;
}
