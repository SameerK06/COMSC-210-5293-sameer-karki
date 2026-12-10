#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class CodonRecord {
private:
    string codon;
    string standardAminoAcid;
    string mitochondrialAminoAcid;
    char oneLetterCode;
    string sideChainClass;
    double hydropathyIndex;
    double codonUsageFreq;
    int pathogenicityWeight;
public:
    CodonRecord() {
        codon = "";
        standardAminoAcid = "";
        mitochondrialAminoAcid = "";
        oneLetterCode = '?';
        sideChainClass = "";
        hydropathyIndex = 0.0;
        codonUsageFreq = 0.0;
        pathogenicityWeight = 1;
    }
    CodonRecord(const string& codon, const string& standardAminoAcid, const string& mitochondrialAminoAcid,
                char oneLetterCode, const string& sideChainClass, double hydropathyIndex,
                double codonUsageFreq, int pathogenicityWeight) {
        this->codon = codon;
        this->standardAminoAcid = standardAminoAcid;
        this->mitochondrialAminoAcid = mitochondrialAminoAcid;
        this->oneLetterCode = oneLetterCode;
        this->sideChainClass = sideChainClass;
        this->hydropathyIndex = hydropathyIndex;
        this->codonUsageFreq = codonUsageFreq;
        this->pathogenicityWeight = pathogenicityWeight;
    }
    string getCodon() const { return this->codon; }
    string getStandardAminoAcid() const { return this->standardAminoAcid; }
    string getMitochondrialAminoAcid() const { return this->mitochondrialAminoAcid; }
    char getOneLetterCode() const { return this->oneLetterCode; }
    string getSideChainClass() const { return this->sideChainClass; }
    double getHydropathyIndex() const { return this->hydropathyIndex; }
    double getCodonUsageFreq() const { return this->codonUsageFreq; }
    int getPathogenicityWeight() const { return this->pathogenicityWeight; }
    void setPathogenicityWeight(int weight) {
        this->pathogenicityWeight = weight;
    }
    void printSummary() const {
        cout << " Codon Triplet             : " << this->codon << "\n"
             << " Standard Nuclear AA       : " << this->standardAminoAcid << " (" << this->oneLetterCode << ")\n"
             << " Mitochondrial Amino Acid  : " << this->mitochondrialAminoAcid << "\n"
             << " Side Chain Class          : " << this->sideChainClass << "\n"
             << " Hydropathy Index          : " << this->hydropathyIndex << "\n"
             << " Codon Usage Freq          : " << this->codonUsageFreq << "\n"
             << " Pathogenicity Weight      : " << this->pathogenicityWeight << "\n";
        if (this->standardAminoAcid != this->mitochondrialAminoAcid) {
            cout << "   [ALERT] Organism Divergence Detected (Nuclear vs. Mitochondrial)\n";
        }
    }
};

string toUpperRNA(const string& input);
int loadCodonDatabase(const string& filesname, unordered_map<string, CodonRecord>& codonTable,
                      unordered_map<char, vector<string>>& reverseTable);
void lookupCodon(const unordered_map<string, CodonRecord>& codonTable);
void lookupSynonymousCodons(unordered_map<char, vector<string>>& reverseTable, unordered_map<string, CodonRecord>& codonTable);
void translateOpenReadingFrame(const std::unordered_map<std::string, CodonRecord>& codonTable);
void printMenu();

int main() {
    // Testing toUpperRNA
    cout << "Testing toUpperRNA function: " << toUpperRNA("acgT") << "\n";
    cout << "Testing toUpperRNA function: " << toUpperRNA("12gT") << "\n";
    cout << "Testing toUpperRNA function: " << toUpperRNA("Ffc!gT") << "\n";
    // Testing loadCodonDatabase
    unordered_map<string, CodonRecord> codonTable;
    unordered_map<char, vector<string>> reverseTable;
    int loaded = loadCodonDatabase("genetic_code.txt", codonTable, reverseTable);
    cout << "Loaded " << loaded << " codon records.\n";
    return 0;
}

string toUpperRNA(const string& input) {
    string cleaned = "";
    int len = static_cast<int>(input.length());
    for (int i = 0; i < len; i++) {
        char ch = input[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - ('a' - 'A'));
        }
        if (ch == 'T') {
            ch = 'U';
        }
        cleaned += ch;
    }
    return cleaned;
}

int loadCodonDatabase(const string& filesname, unordered_map<string, CodonRecord>& codonTable,
                      unordered_map<char, vector<string>>& reverseTable) {
    ifstream inFile(filesname.c_str());
    if (!inFile) {
        cout << "   [ERROR] Unable to open file: " << filesname << "\n";
        return -1;
    }
    string codon;
    string stdAA;
    string mitoAA;
    string sideChain;
    char code;
    double hydro;
    double usage;
    int weight;
    int count = 0;
    while (inFile >> codon >> stdAA >> mitoAA >> code >> sideChain >> hydro >> usage >> weight) {
        CodonRecord record(codon, stdAA, mitoAA, code, sideChain, hydro, usage, weight);
        codonTable[codon] = record;
        reverseTable[code].push_back(codon);
        count++;
    }
    inFile.close();
    return count;
}

void lookupCodon(const unordered_map<string, CodonRecord>& codonTable) {
    string query;
    cout << "\nEnter 3-nucleotide codon: ";
    cin >> query;
    query = toUpperRNA(query);
    unordered_map<string, CodonRecord>::const_iterator it = codonTable.find(query);
    if (it == codonTable.end()) {
        cout << "   [ERROR] Codon not found: " << query << "\n";
        return;
    }
    cout << "\n--- Codon Hash Table Record ---\n";
    it->second.printSummary();
}

void lookupSynonymousCodons(unordered_map<char, vector<string>>& reverseTable, unordered_map<string, CodonRecord>& codonTable) {
    char code;
    cout << "\nEnter 1-letter IUPAC amino acid code: ";
    cin >> code;
    if (code >= 'a' && code <= 'z') {
        code = static_cast<char>(code - ('a' - 'A'));
    }
    unordered_map<char, vector<string>>::const_iterator it = reverseTable.find(code);
    if (it == reverseTable.end()) {
        cout << "   [ERROR] No codons found for amino acid: " << code << "\n";
        return;
    }
    const vector<string>& synonyms = it->second;
    int total = static_cast<int>(synonyms.size());
    cout << "\n--- Synonymous Codons for " << code << " (" << total << " found) ---\n";
    for (int i  = 0; i < total; i++) {
        unordered_map<string, CodonRecord>::const_iterator recIt = codonTable.find(synonyms[i]);
        if (recIt != codonTable.end()) {
            cout << " " << (i+1) << ". " << recIt->second.getCodon()
                 << " | Standard: " << recIt->second.getStandardAminoAcid()
                 << " | Usage: " << recIt->second.getCodonUsageFreq() << "/1000\n";
        }
    }
}

void translateOpenReadingFrame(const unordered_map<string, CodonRecord>& codonTable) {
    string strand;
    int mode = 1;
    cout << "\nEnter mRNA/cDNA sequence: ";
    cin >> strand;
    cout << "Select translation table (1 = Standard Nuclear, 2 = Vertebrate Mitochondrial): ";
    cin >> mode;
    strand = toUpperRNA(strand);
    int len = static_cast<int>(strand.length());
    if (len < 3) {
        cout << "   [ERROR] Sequence too short to translate. Must be at least 3 nucleotides long.\n";
        return;
    }
    cout << "\n--- Frame +1 Hash-Table Translation --\n";
    cout << "Polypeptide (1-letter): ";
    string peptide;
    int codonCount = 0;
    double netHydropathy = 0.0;
    for (int i = 0; i <= len - 3; i += 3) {
        string triplet = strand.substr(i, 3);
        unordered_map<string, CodonRecord>::const_iterator recIt = codonTable.find(triplet);
        if (recIt == codonTable.end()) {
            peptide += "?";
        } else {
            const CodonRecord& rec = recIt->second;
            codonCount++;
            netHydropathy += rec.getHydropathyIndex();
            if (mode == 2 && rec.getMitochondrialAminoAcid() == "Tryptophan") {
                peptide += "W";
            } else if (mode == 2 && rec.getMitochondrialAminoAcid() == "Stop_Mito") {
                peptide += '*';
            } else if (mode == 2 && rec.getMitochondrialAminoAcid() == "Methionine") {
                peptide += 'M';
            } else {
                peptide += rec.getOneLetterCode();
            }
        }
    }
    cout << peptide << "\n";
    cout << "Codons Translated      : " << codonCount << "\n";
    if (codonCount > 0) {
            cout << "Mean Hydropathy Index   : " << (netHydropathy / codonCount) << "\n";
    }
}

void printMenu() {
    
}