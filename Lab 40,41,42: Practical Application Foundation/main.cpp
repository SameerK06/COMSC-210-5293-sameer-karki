#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <cmath>
#include <map>
#include <stack>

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

struct MutationEdge {
    string targetCodon;
    int nucleotidePos;
    char fromBase;
    char toBase;
    string mutationType;
    double cost;
};

struct DijkstraNode {
    string codon;
    double dist;
    bool operator>(const DijkstraNode& other) const {
        return this->dist > other.dist;
    }
};

struct VariantImpact {
    string variantID;
    string geneSymbol;
    int codonPosition;
    string wildCodon;
    string mutantCodon;
    string effectClass;
    double riskScore;
    bool operator<(const VariantImpact& other) const {
        return riskScore < other.riskScore;
    }
};

struct TranscriptRecord {
    string variantID;
    string geneSymbol;
    string wildTypeMRNA;
    string mutantMRNA;
};

struct SequenceState {
    string sequence;
    string actionDescription;
};

// Structure 5
string translateQuickPeptide(const string& rna, const unordered_map<string, CodonRecord>& codonTable);
bool isValidRNASequence(const string& rna);
void simulateMutationWithUndo(const unordered_map<string, CodonRecord>& codonTable,
                              const vector<TranscriptRecord>& transcripts);

// Structure 4
void buildHydropathyBST(const unordered_map<string, CodonRecord>& codonTable,
                        map<double, vector<string>>& hydropathyBST);
void queryHydropathyRange(const unordered_map<string, CodonRecord>& codonTable,
                          const map<double, vector<string>>& hydropathyBST);
// Structure 2
bool isTransition(char b1, char b2);
int buildMutationGraph(const unordered_map<string, CodonRecord>& codonTable,
                       unordered_map<string, vector<MutationEdge>>& mutationGraph);
void findShortestMutationPath(const unordered_map<string, CodonRecord>& codonTable,
                      const unordered_map<string, vector<MutationEdge>>& mutationGraph);
// Structure 3
int loadTranscriptDatabase(const string& filename, vector<TranscriptRecord>& transcripts);
VariantImpact evaluateCodonChange(const string& varID, const string& gene, int codonIdx,
                                  const CodonRecord& wt, const CodonRecord& mut);
void rankTranscriptVariants(const unordered_map<string, CodonRecord>& codonTable,
                            const vector<TranscriptRecord>& transcripts);
// Day 1 function prototypes
string toUpperRNA(const string& input);
int loadCodonDatabase(const string& filesname, unordered_map<string, CodonRecord>& codonTable,
                      unordered_map<char, vector<string>>& reverseTable);
void lookupCodon(const unordered_map<string, CodonRecord>& codonTable);
void lookupSynonymousCodons(unordered_map<char, vector<string>>& reverseTable, unordered_map<string, 
                            CodonRecord>& codonTable);
void translateOpenReadingFrame(const unordered_map<string, CodonRecord>& codonTable);
void printMenu();

int main() {
    unordered_map<string, CodonRecord> codonTable;
    unordered_map<char, vector<string>> reverseTable;
    unordered_map<string, vector<MutationEdge> > mutationGraph;
    vector<TranscriptRecord> transcripts;
    map<double, vector<string>> hydropathyBST;
    int loaded = loadCodonDatabase("genetic_code.txt", codonTable, reverseTable);
    if (loaded <= 0) {
        cout << "   [ERROR] Failed to load codon database.\n";
        return 1;
    }
    cout << "   [INFO] Loaded " << loaded << " codon records.\n";
    int transcriptCount = loadTranscriptDatabase("transcripts.txt", transcripts);
    if (transcriptCount > 0) {
        cout << "   [INFO] Loaded " << transcriptCount << " patient transcript records for Max-Heap analysis.\n";
    } else {
        cout << "   [ERROR] transcripts.txt not found; interactive variant scoring still available.\n";
    }
    int edgeCount = buildMutationGraph(codonTable, mutationGraph);
    cout << "   [INFO] Built Weighted Directed Mutation Graph (" << mutationGraph.size()
         << " vertices, " << edgeCount << " edges).\n";
    buildHydropathyBST(codonTable, hydropathyBST);
    cout << "   [INFO] Indexed " << hydropathyBST.size() 
         << " distinct hydropathy keys into Binary Search Tree (std::map).\n"; // bit over in my screen so new line
    int choice = 0;
    while (choice != 8) {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "   [ERROR] Invalid input. Please enter a number from 1 to 8.\n";
            continue;
        }
        if (choice == 1) {
            lookupCodon(codonTable);
        } else if (choice == 2) {
            lookupSynonymousCodons(reverseTable, codonTable);
        } else if (choice == 3) {
            translateOpenReadingFrame(codonTable);
        } else if (choice == 4) {
            findShortestMutationPath(codonTable, mutationGraph);
        } else if (choice == 5) {
            rankTranscriptVariants(codonTable, transcripts);
        } else if (choice == 6) {
            queryHydropathyRange(codonTable, hydropathyBST);
        } else if ( choice == 7) {
            cout << "\n   [NOTICE] This module is coming soon (scheduled for Lab 42).\n";
        } else if (choice == 8) {
            cout << "\n   [INFO] Exiting Genetic Code Analyzer. Session complete.\n";
        } else {
            cout << "\n   [ERROR] Invalid option. Please select 1-8.\n";
        }
    }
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

void lookupSynonymousCodons(unordered_map<char, vector<string>>& reverseTable, unordered_map<string,
                            CodonRecord>& codonTable) {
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
    cout << "\n==============================================================\n";
    cout << "  MULTI-ORGANISM GENETIC CODE & MUTATION NETWORK ANALYZER\n";
    cout << "==============================================================\n";
    cout << "  [Hash Table Engine - Active]\n";
    cout << "  1. Lookup Codon Record\n";
    cout << "  2. Reverse-Translate Amino Acid\n";
    cout << "  3. Translate mRNA Strand\n";
    cout << "  4. Shortest Evolutionary Mutation Path\n";
    cout << "  5. Rank Patient Transcript Variants by Risk\n";
    cout << "  6. Hydropathy & Stability Range Query\n";
    cout << "  [Stack Modules - Planned]\n";
    cout << "  7. Simulate Point Mutation & Rollback Edit (Undo Stack - coming soon)\n";
    cout << "  8. Exit Program\n";
    cout << "Select an option (1-8): ";
}

bool isTransition(char b1, char b2) {
    if ((b1 == 'A' && b2 == 'G') || (b1 == 'G' && b2 == 'A')) {
        return true;
    }
    if ((b1 == 'C' && b2 == 'U') || (b1 == 'U' && b2 == 'C')) {
        return true;
    }
    return false;
}

int buildMutationGraph(const unordered_map<string, CodonRecord>& codonTable,
                      unordered_map<string, vector<MutationEdge>>& mutationGraph) {
    char bases[4] = {'U', 'C', 'A', 'G'};
    int totalEdges = 0;
    for (unordered_map<string, CodonRecord>::const_iterator it = codonTable.begin(); it != codonTable.end(); it++) {
        const string& srcCodon = it->first;
        const CodonRecord& srcRec = it->second;
        for (int pos = 0; pos < 3; pos++) {
            for (int b = 0; b < 4; b++) {
                if (bases[b] == srcCodon[pos]) {
                    continue;
                }
                string dstCodon = srcCodon;
                dstCodon[pos] = bases[b];
                unordered_map<string, CodonRecord>::const_iterator dstIt = codonTable.find(dstCodon);
                if (dstIt != codonTable.end()) {
                    const CodonRecord& dstRec = dstIt->second;
                    double baseCost = isTransition(srcCodon[pos], bases[b]) ? 1.0 : 2.5;
                    double hydroShift = fabs(srcRec.getHydropathyIndex() - dstRec.getHydropathyIndex());
                    double weight = baseCost + (0.5 * hydroShift);

                    string mutLabel = "Missense";
                    if (srcRec.getOneLetterCode() == dstRec.getOneLetterCode()) {
                        mutLabel = "Silent";
                    } else if (dstRec.getOneLetterCode() == '*') {
                        mutLabel = "Nonsense";
                        weight += 10.0;
                    } else if (srcRec.getOneLetterCode() == '*') {
                        mutLabel = "Readthrough";
                        weight += 8.0;
                    }
                    MutationEdge edge;
                    edge.targetCodon = dstCodon;
                    edge.nucleotidePos = pos + 1;
                    edge.fromBase = srcCodon[pos];
                    edge.toBase = bases[b];
                    edge.mutationType = mutLabel;
                    edge.cost = weight;
                    mutationGraph[srcCodon].push_back(edge);
                    totalEdges++;
                }
            }
        }
    }
    return totalEdges;
}

void findShortestMutationPath(const unordered_map<string, CodonRecord>& codonTable,
                              const unordered_map<string, vector<MutationEdge>>& mutationGraph) {
    string startCodon, endCodon;
    cout << "\nEnter starting wild-type codon: ";
    cin >> startCodon;
    cout << "Enter target mutant codon: ";
    cin >> endCodon;
    startCodon = toUpperRNA(startCodon);
    endCodon = toUpperRNA(endCodon);
    if (codonTable.find(startCodon) == codonTable.end() ||
        codonTable.find(endCodon) == codonTable.end()) {
        cout << "   [ERROR] One or both codons are invalid 3-base RNA triplets.\n";
        return;
    }
    if (startCodon == endCodon) {
        cout << "\n   [INFO] Source and target codons are identical (" << startCodon << "). Cost = 0.0\n";
        return;
    }
    unordered_map<string, double> dist;
    unordered_map<string, string> parentCodon;
    unordered_map<string, MutationEdge> parentEdge;
    for (unordered_map<string, CodonRecord>::const_iterator it = codonTable.begin(); it != codonTable.end(); it++) {
        dist[it->first] = 1e9; // Large Value (make it a constant later on)
    }
    priority_queue<DijkstraNode, vector<DijkstraNode>, greater<DijkstraNode>> pq;
    dist[startCodon] = 0.0;
    DijkstraNode startNode;
    startNode.codon = startCodon;
    startNode.dist = 0.0;
    pq.push(startNode);
    
    while (!pq.empty()) {
        DijkstraNode current = pq.top();
        pq.pop();
        if (current.dist > dist[current.codon]) {
            continue;
        }
        if (current.codon == endCodon) {
            break;
        }
        unordered_map<string, vector<MutationEdge>>::const_iterator adjIt = mutationGraph.find(current.codon);
        if (adjIt == mutationGraph.end()) {
            continue;
        }
        const vector<MutationEdge>& edges = adjIt->second;
        int edgeCount = static_cast<int>(edges.size());
        for (int i = 0; i < edgeCount; i++) {
            const MutationEdge& e = edges[i];
            double nextDist = current.dist + e.cost;
            if (nextDist < dist[e.targetCodon]) {
                dist[e.targetCodon] = nextDist;
                parentCodon[e.targetCodon] = current.codon;
                parentEdge[e.targetCodon] = e;
                DijkstraNode nextNode;
                nextNode.codon = e.targetCodon;
                nextNode.dist = nextDist;
                pq.push(nextNode);
            }
        }
    }
    if (dist[endCodon] == 1e9) {
        cout << "   [ERROR] No evolutionary path found.\n";
        return; 
    }
    vector<string> pathCodons;
    vector<MutationEdge> pathSteps;
    string curr = endCodon;
    while (curr != startCodon) {
        pathCodons.push_back(curr);
        pathSteps.push_back(parentEdge[curr]);
        curr = parentCodon[curr];
    }
    pathCodons.push_back(startCodon);
    cout << "\n--- Dijkstra Minimum-Cost Evolutionary Pathway (" << startCodon << " -> " << endCodon << ") ---\n";
    cout << "Total Biochemical Transition Cost : " << dist[endCodon] << "\n";
    cout << "Single-Nucleotide Steps Required  : " << pathSteps.size() << "\n\n";
    int steps = static_cast<int>(pathSteps.size());
    for (int i = steps - 1; i >= 0; i--) {
        string fromC = pathCodons[i + 1];
        string toC = pathCodons[i];
        const MutationEdge& step = pathSteps[i];
        const CodonRecord& fromRec = codonTable.find(fromC)->second;
        const CodonRecord& toRec = codonTable.find(toC)->second;
        cout << "  Step " << (steps - i) << ": " << fromC << " (" << fromRec.getStandardAminoAcid() << ")"
             << " ---> " << toC << " (" << toRec.getStandardAminoAcid() << ")\n"
             << "          Pos " << step.nucleotidePos << " [" << step.fromBase << "->" << step.toBase << "] | "
             << step.mutationType << " | Step Cost: " << step.cost << "\n";
    }
}

int loadTranscriptDatabase(const string& filename, vector<TranscriptRecord>& transcripts) {
    ifstream inFile(filename.c_str());
    if (!inFile) {
        return 0;
    }
    TranscriptRecord rec;
    int count = 0;
    while (inFile >> rec.variantID >> rec.geneSymbol >> rec.wildTypeMRNA >> rec.mutantMRNA) {
        rec.wildTypeMRNA = toUpperRNA(rec.wildTypeMRNA);
        rec.mutantMRNA = toUpperRNA(rec.mutantMRNA);
        transcripts.push_back(rec);
        count++;
    }
    inFile.close();
    return count;
}

VariantImpact evaluateCodonChange(const string& varID, const string& gene, int codonIdx,
                                  const CodonRecord& wt, const CodonRecord& mut) {
    VariantImpact impact;
    impact.variantID = varID;
    impact.geneSymbol = gene;
    impact.codonPosition = codonIdx;
    impact.wildCodon = wt.getCodon();
    impact.mutantCodon = mut.getCodon();
    double hydroDelta = fabs(wt.getHydropathyIndex() - mut.getHydropathyIndex());
    double usageDrop = 0.0;
    if (wt.getCodonUsageFreq() > mut.getCodonUsageFreq()) {
        usageDrop = (wt.getCodonUsageFreq() - mut.getCodonUsageFreq()) * 0.25;
    }
    double baseSeverity = static_cast<double>(mut.getPathogenicityWeight()) * 5.0;
    if (codonIdx == 1 && wt.getCodon() == "AUG" && mut.getCodon() != "AUG") {
        impact.effectClass = "START-LOSS (Frameshift/Null)";
        impact.riskScore = 95.0 + hydroDelta;
    } else if (wt.getOneLetterCode() != '*' && mut.getOneLetterCode() == '*') {
        impact.effectClass = "NONSENSE (Premature Stop)";
        impact.riskScore = 85.0 + baseSeverity * 0.2 + hydroDelta;
    } else if (wt.getOneLetterCode() == '*' && mut.getOneLetterCode() != '*') {
        impact.effectClass = "STOP-LOSS (Readthrough)";
        impact.riskScore = 75.0 + hydroDelta;
    } else if (wt.getOneLetterCode() != mut.getOneLetterCode()) {
        if (wt.getSideChainClass() != mut.getSideChainClass()) {
            impact.effectClass = "RADICAL MISSENSE (" + wt.getSideChainClass() + "->" + mut.getSideChainClass() + ")";
            impact.riskScore = baseSeverity + (hydroDelta * 4.5) + usageDrop + 15.0;
        } else {
            impact.effectClass = "CONSERVATIVE MISSENSE";
            impact.riskScore = baseSeverity + (hydroDelta * 2.5) + usageDrop;
        }
    } else {
        impact.effectClass = "SILENT / WOBBLE";
        impact.riskScore = (baseSeverity * 0.2) + usageDrop;
    }
    return impact;
}

void rankTranscriptVariants(const unordered_map<string, CodonRecord>& codonTable,
                            const vector<TranscriptRecord>& transcripts) {
    int subChoice = 1;
    cout << "\n--- Clinical Variant Risk Max-Heap Analyzer ---\n";
    cout << "  1. Batch-Rank All Loaded Patient Transcripts (" << transcripts.size() << " records)\n";
    cout << "  2. Analyze Custom Wild-Type vs. Mutant mRNA Pair\n";
    cout << "Select mode (1-2): ";
    cin >> subChoice;
    priority_queue<VariantImpact> riskHeap;
    if (subChoice == 1) {
        if (transcripts.empty()) {
            cout << "   [ERROR] No batch transcripts loaded from transcripts.txt.\n";
            return;
        }
        int totalRecs = static_cast<int>(transcripts.size());
        for (int t = 0; t < totalRecs; t++) {
            const TranscriptRecord& tr = transcripts[t];
            int minLen = static_cast<int>(tr.wildTypeMRNA.length() < tr.mutantMRNA.length()
                                          ? tr.wildTypeMRNA.length() : tr.mutantMRNA.length());
            for (int i = 0; i <= minLen - 3; i += 3) {
                string wtTriplet = tr.wildTypeMRNA.substr(i, 3);
                string mutTriplet = tr.mutantMRNA.substr(i, 3);
                if (wtTriplet != mutTriplet) {
                    unordered_map<string, CodonRecord>::const_iterator wtIt = codonTable.find(wtTriplet);
                    unordered_map<string, CodonRecord>::const_iterator mutIt = codonTable.find(mutTriplet);
                    if (wtIt != codonTable.end() && mutIt != codonTable.end()) {
                        VariantImpact imp = evaluateCodonChange(tr.variantID, tr.geneSymbol, (i / 3) + 1,
                                                                wtIt->second, mutIt->second);
                        riskHeap.push(imp);
                    }
                }
            }
        }
    } else if (subChoice == 2) {
        string gene;
        string wtSeq;
        string mutSeq;
        cout << "Enter gene symbol: ";
        cin >> gene;
        cout << "Enter wild-type mRNA sequence: ";
        cin >> wtSeq;
        cout << "Enter mutant mRNA sequence: ";
        cin >> mutSeq;
        wtSeq = toUpperRNA(wtSeq);
        mutSeq = toUpperRNA(mutSeq);
        int minLen = static_cast<int>(wtSeq.length() < mutSeq.length() ? wtSeq.length() : mutSeq.length());
        for (int i = 0; i <= minLen - 3; i += 3) {
            string wtTriplet = wtSeq.substr(i, 3);
            string mutTriplet = mutSeq.substr(i, 3);
            if (wtTriplet != mutTriplet) {
                unordered_map<string, CodonRecord>::const_iterator wtIt = codonTable.find(wtTriplet);
                unordered_map<string, CodonRecord>::const_iterator mutIt = codonTable.find(mutTriplet);
                if (wtIt != codonTable.end() && mutIt != codonTable.end()) {
                    VariantImpact imp = evaluateCodonChange("CUSTOM-01", gene, (i / 3) + 1,
                                                            wtIt->second, mutIt->second);
                    riskHeap.push(imp);
                }
            }
        }
    } else {
        cout << "   [ERROR] Invalid mode selected.\n";
        return;
    }
    if (riskHeap.empty()) {
        cout << "   [INFO] No codon-level differences detected between wild-type and mutant sequences.\n";
        return;
    }
    int topN = 10;
    cout << "How many top-ranked variants would you like to see: ";
    cin >> topN;
    if (topN <= 0) {
        topN = 5;
    }
    cout << "\n=== Max-Heap Priority Queue Output (Highest Pathogenicity First) ===\n";
    int rank = 1;
    while (!riskHeap.empty() && rank <= topN) {
        VariantImpact topVar = riskHeap.top();
        riskHeap.pop();
        cout << "  #" << rank << " [" << topVar.variantID << " | Gene: " << topVar.geneSymbol << "]"
             << " Risk Score: " << topVar.riskScore << "\n"
             << "      Codon #" << topVar.codonPosition << ": " << topVar.wildCodon
             << " -> " << topVar.mutantCodon << " | Class: " << topVar.effectClass << "\n";
        rank++;
    }
}

void buildHydropathyBST(const unordered_map<string, CodonRecord>& codonTable,
                        map<double, vector<string>>& hydropathyBST) {
    for (unordered_map<string, CodonRecord>::const_iterator it = codonTable.begin(); it != codonTable.end(); it++) {
        double hydro = it->second.getHydropathyIndex();
        hydropathyBST[hydro].push_back(it->first);
    }
}

void queryHydropathyRange(const unordered_map<string, CodonRecord>& codonTable,
                          const map<double, vector<string>>& hydropathyBST) {
    double minHydro = -4.5;
    double maxHydro = 4.5;
    cout << "\n--- Binary Search Tree (std::map) Hydropathy Range Query ---\n";
    cout << "Scale reference: -4.5 (Most Hydrophilic/Basic) to +4.5 (Most Hydrophobic)\n";
    cout << "Enter minimum hydropathy: ";
    if (!(cin >> minHydro)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "   [ERROR] Invalid numeric value for minimum hydropathy.\n";
        return;
    }
    cout << "Enter maximum hydropathy: ";
    if (!(cin >> maxHydro)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "   [ERROR] Invalid numeric value for maximum hydropathy.\n";
        return;
    }
    if (minHydro > maxHydro) {
        cout << "   [ERROR] Minimum hydropathy (" << minHydro << ") cannot exceed maximum (" << maxHydro << ").\n";
        return;
    }
    map<double, vector<string>>::const_iterator lowIt = hydropathyBST.lower_bound(minHydro);
    map<double, vector<string>>::const_iterator highIt = hydropathyBST.upper_bound(maxHydro);
    int matchCount = 0;
    cout << "\n=== BST Ordered Range Results [" << minHydro << " to " << maxHydro << "] ===\n";
    for (map<double, vector<string>>::const_iterator it = lowIt; it != highIt; it++) {
        const vector<string>& codons = it->second;
        int total = static_cast<int>(codons.size());
        for (int i = 0; i < total; i++) {
            unordered_map<string, CodonRecord>::const_iterator recIt = codonTable.find(codons[i]);
            if (recIt != codonTable.end()) {
                const CodonRecord& rec = recIt->second;
                matchCount++;
                cout << "  " << matchCount << ". [Hydro: " << it->first << "] " << rec.getCodon() << " -> "
                     << rec.getStandardAminoAcid() << " (" << rec.getOneLetterCode() << ") | Class: "
                     << rec.getSideChainClass() << " | RiskWt: " << rec.getPathogenicityWeight() << "/10\n";
            }
        }
    }
    if (matchCount == 0) {
        cout << "   [INFO] No codons found in the specified hydropathy window.\n";
    } else {
        cout << "Total Matching Codons Retrieved in Sorted BST Order: " << matchCount << "\n";
    }
}

bool isValidRNASequence(const string& rna) {
    int len = static_cast<int>(rna.size());
    if (len == 0) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        char ch = rna[i];
        if (ch != 'A' && ch != 'U' && ch != 'C' && ch != 'G') {
            return false;
        }
    }
    return true;
}

string translateQuickPeptide(const string& rna, const unordered_map<string, CodonRecord>& codonTable) {
    string peptide = "";
    int len = static_cast<int>(rna.size());
    for (int i = 0; i < len; i += 3) {
        string triplet = rna.substr(i, 3);
        unordered_map<string, CodonRecord>::const_iterator it = codonTable.find(triplet);
        if (it == codonTable.end()) {
            peptide += '?';
        } else {
            peptide += it->second.getOneLetterCode();
        }
    }
    return peptide;
}

void simulateMutationWithUndo(const unordered_map<string, CodonRecord>& codonTable,
                              const vector<TranscriptRecord>& transcripts) {
    string activeSeq = "AUGGUGCACCUGACUCCUGAGGAGAAG";
    string activeLabel = "HBB-Default";
    if (!transcripts.empty()) {
        activeSeq = transcripts[0].wildTypeMRNA;
        activeLabel = transcripts[0].variantID + " (" + transcripts[0].geneSymbol + ")";
    }
    stack<SequenceState> editStack;
    int simChoice = 0;
    while (simChoice) {
        cout << "\n--- Interactive Point-Mutation ---\n";
        cout << "  Active Transcript : " << activeLabel << "\n";
        cout << "  Current mRNA      : " << activeSeq << " (Length: " << activeSeq.length() << " nt)\n";
        cout << "  Frame +1 Peptide  : " << translateQuickPeptide(activeSeq, codonTable) << "\n";
        cout << "  Undo Stack Depth  : " << editStack.size() << " saved state(s)\n";
        cout << "  ------------------------------------------------------------\n";
        cout << "  1. Load Custom mRNA Sequence\n";
        cout << "  2. Apply Point Substitution (1-based position)\n";
        cout << "  3. Insert Single Nucleotide (Frameshift)\n";
        cout << "  4. Delete Single Nucleotide (Frameshift)\n";
        cout << "  5. Undo Last Mutation (Pop Undo Stack)\n";
        cout << "  6. Return to Main Menu\n";
        cout << "Select simulator action (1-6): ";
        if (!(cin >> simChoice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "   [ERROR] Invalid input. Enter a number from 1 to 6\n";
            continue;
        }
        if (simChoice == 1) {
            string newSeq;
            cout << "Enter new mRNA/cDNA sequence: ";
            cin >> newSeq;
            if (!isValidRNASequence(newSeq) || newSeq.length() < 3) {
                cout << "   [ERROR] Sequence must have at least 3 valid nucleotides (A, U, C, G, T)\n";
                continue;
            }
            SequenceState prev;
            prev.sequence = activeSeq;
            prev.actionDescription = "Loaded custom sequence";
            editStack.push(prev);
            activeSeq = newSeq;
            activeLabel = "Custom-User-Transcript";
            cout << "   [INFO] Sequence updated. Previous state pushed to Undo Stack\n";
        } else if (simChoice == 2) {
            int pos = 0;
            string baseInput;
            int maxPos = static_cast<int>(activeSeq.length());
            cout << "Enter 1-based nucleotide position (1-" << maxPos << "): ";
            if (!(cin >> pos) || pos < 1 || pos > maxPos) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "   [ERROR] Position out of range (must be 1-" << maxPos << ")\n";
                continue;
            }
            cout << "Enter replacement nucleotide (A, U, C, G or T): ";
            cin >> baseInput;
            baseInput = toUpperRNA(baseInput);
            if (baseInput.length() != 1 || !isValidRNASequence(baseInput)) {
                cout << "   [ERROR] Invalid nucleotide base\n";
                continue;
            }
            char oldBase = activeSeq[pos - 1];
            char newBase = baseInput[0];
            if (oldBase == newBase) {
                cout << "   [INFO] Position " << pos << " is already '" << newBase << "'. No change made\n";
                continue;
            }
            SequenceState prev;
            prev.sequence = activeSeq;
            prev.actionDescription = "Point mutation at pos " + to_string(pos) + " (" + oldBase + "->" + newBase + ")";
            editStack.push(prev);
            activeSeq[pos - 1] = newBase;
            cout << "   [INFO] Applied " << prev.actionDescription << ". State saved to Undo Stack\n";
        } else if (simChoice == 3) {
            int pos = 0;
            string baseInput;
            int maxPos = static_cast<int>(activeSeq.length());
            cout << "Enter insertion position (1-" << maxPos << "): ";
            if (!(cin >> pos) || pos < 1 || pos > maxPos) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "   [ERROR] Position out of range (must be 1-" << maxPos << ")\n";
                continue;
            }
            cout << "Enter nucleotide to insert (A, U, C, G, or T): ";
            cin >> baseInput;
            baseInput = toUpperRNA(baseInput);
            if (baseInput.length() != 1 || !isValidRNASequence(baseInput)) {
                cout << "   [ERROR] Invalid nucleotide base.\n";
                continue;
            }
            SequenceState prev;
            prev.sequence = activeSeq;
            prev.actionDescription = "Inserted '" + baseInput + "' at pos " + to_string(pos);
            editStack.push(prev);
            activeSeq.insert(pos - 1, baseInput);
            cout << "   [INFO] " << prev.actionDescription << ". State saved to Undo Stack\n";
        } else if (simChoice == 4) {
            int pos = 0;
            int maxPos = static_cast<int>(activeSeq.length());
            if (maxPos <= 3) {
                cout << "   [ERROR] Cannot delete below minimum 3-nucleotide length.\n";
                continue;
            }
            cout << "Enter position to delete (1-" << maxPos << "): ";
            if (!(cin >> pos) || pos < 1 || pos > maxPos) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "   [ERROR] Deletion position out of range (1-" << maxPos << ").\n";
                continue;
            }
            char removed = activeSeq[pos - 1];
            SequenceState prev;
            prev.sequence = activeSeq;
            prev.actionDescription = "Deleted '" + string(1, removed) + "' at pos " + to_string(pos);
            editStack.push(prev);
            activeSeq.erase(pos - 1, 1);
            cout << "   [INFO] " << prev.actionDescription << ". State saved to Undo Stack\n";
        } else if (simChoice == 5) {
            if (editStack.empty()) {
                cout << "   [ERROR] Undo Stack is empty. No previous mutations to revert.\n";
                continue;
            }
            SequenceState lastState = editStack.top();
            editStack.pop();
            activeSeq = lastState.sequence;
            cout << "   [INFO] Reverted: " << lastState.actionDescription << "\n";
        } else if (simChoice == 6) {
            cout << "   [INFO] Returning to Main Menu\n";
        } else {
            cout << "   [ERROR] Invalid simulator choice. Select 1-6.\n";
        }
    }
}