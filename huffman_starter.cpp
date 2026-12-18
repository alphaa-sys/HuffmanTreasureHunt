// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: Alpha  &  Mikiyas
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.
const ll MOD = 1000000007LL;
ll checksum(const string& s) {
    ll h = 0;
    for (unsigned char b : s) h = (h * 131 + b) % MOD;
    return h;
}

// Reads a whole file (text or binary) into a string of bytes.
string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) { cerr << "Cannot open " << path << "\n"; exit(1); }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string& path) {
    istringstream in(readFile(path)); string line; vector<string> parts;
    while (getline(in, line)) {
        if (!line.empty() && line[0] == '#') {
            if (line.find("Part") != string::npos) parts.push_back("");
            continue;
        }
        if (parts.empty()) parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string& s) { string b; for (char c : s) if (c == '0' || c == '1') b += c; return b; }

// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.

string solveStep1(){
    //driver:mikiyas;
    string object= readFile("/home/mikiyas/Desktop/mikiyas/CS assignment/HuffmanTreasureHunt/s1_text.txt");
    int s = object.size();
    vector<pair<char,int>> map;
    //driver: alpha;
    for(size_t i = 0;i < s; i++){
        char h =(object[i]);
        auto it = find_if(map.begin(), map.end(), [h](const auto& p) {
            return p.first == h;
            });

        if(it == map.end()){
            pair<char,int> p = {h,1};
            map.push_back(p);
        }
        else{
            it->second += 1;
        }
    }
    sort(map.begin(),map.end(),[](const auto& a, const auto& b){
        if(a.second == b.second){
            return a.first < b.first;
        }
        return a.second > b.second;
    });
    string ans = "";
    for(pair<char,int> p: map){
        int keys = p.first;
        ans+= keys;
    }
    return ans; 
}

string solveStep2(){
    // driver alpha // 
     vector<string> object= partsOf("/home/mikiyas/Desktop/mikiyas/CS assignment/HuffmanTreasureHunt/s2_table.txt");
    string part_A = object[0];
    string part_B = onlyBits(object[1]);
    istringstream in(part_A);
    int ascii;
    string code;
    map< string, char> map;
    while (in >> ascii >> code) {
        char letter = (char)ascii;
        map[code]= letter;
    }
    //driver :mikiyas;
    int len = part_B.size();
    int count = 0;
    string check = "";
    string ans = "";
    while(count<len){
        check+=part_B[count];
        auto it = map.find(check);
        if(it!=map.end()){
            ans += map[check];
            check = "";
        }
        count++;
    }
    return ans;
    }
string solveStep3()  {
    // driver alpha // 
     vector<string> object= partsOf("/home/mikiyas/Desktop/mikiyas/CS assignment/HuffmanTreasureHunt/clue1_codebook.txt");
    string part_A = object[0];
    string part_B = onlyBits(object[1]);
    istringstream in(part_A);
    int ascii;
    string code;
    map< string, char> map;
    while (in >> ascii >> code) {
        char letter = (char)ascii;
        map[code]= letter;
    }
    //driver :mikiyas;
    int len = part_B.size();
    int count = 0;
    string check = "";
    string ans = "";
    while(count<len){
        check+=part_B[count];
        auto it = map.find(check);
        if(it!=map.end()){
            ans += map[check];
            check = "";
        }
        count++;
    }
    return ans; }
string solveStep4()  { 
    // driver: mikiyas;
    vector<string> object= partsOf("/home/mikiyas/Desktop/mikiyas/CS assignment/HuffmanTreasureHunt/s4_queue.txt");
    string obj = object[0];
    priority_queue<pair<int,char>,vector<pair<int,char>>,greater<pair<int,char>>> pq;
    istringstream in(obj);
    int number;
    char letter;
    while (in >> number >> letter) {
        pq.push({number,letter});
    }
    string ans = "";
    while(!pq.empty()){
        ans += pq.top().second;
        pq.pop();
    }
    return ans;
    }

// driver: alpha
struct Node{
    int ch;
    long long freq;
    int left;
    int right;
};

vector<Node> tree = {};
vector<string> codes(256, "");

// driver: mikiyas
void go(int id, string s){
    if((tree[id].left == -1) && (tree[id].right == -1)){
        codes[tree[id].ch] = s;
        return;
    }
    if(tree[id].left != -1){
        go(tree[id].left, s + "0");
    }
    if(tree[id].right != -1){
        go(tree[id].right, s + "1");
    }
}

string solveStep5(){
    // driver: alpha
    vector<string> parts = partsOf("/home/mikiyas/Desktop/mikiyas/CS assignment/HuffmanTreasureHunt/s5_freq.txt");
    if(parts.size() == 0){
        return "";
    }
    istringstream ss(parts[0]);
    vector<pair<int, long long>> v = {};
    int ch;
    long long f;
    while(ss>>ch>>f){
        v.push_back({ch, f});
    }

    int si = v.size();
    if(si == 0){
        return "";
    }
    if(si == 1){
        return "0";
    }

    // driver: mikiyas
    tree.clear();
    codes.assign(256, "");
    sort(v.begin(), v.end());
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

    for(int i = 0 ; i < si;i++){
        Node nd;
        nd.ch = v[i].first;
        nd.freq = v[i].second;
        nd.left = -1;
        nd.right = -1;
        tree.push_back(nd);
        pq.push({nd.freq, i});
    }

    // driver: alpha
    while(pq.size() > 1){
        pair<long long, int> p1 = pq.top();
        pq.pop();
        pair<long long, int> p2 = pq.top();
        pq.pop();

        Node parent;
        parent.ch = -1;
        parent.freq = p1.first + p2.first;
        parent.left = p1.second;
        parent.right = p2.second;

        int new_id = tree.size();
        tree.push_back(parent);
        pq.push({parent.freq, new_id});
    }

    // driver: mikiyas
    int root = pq.top().second;
    go(root, "");

    string ans = "";
    for(int i = 0 ; i < si;i++){
        ans += codes[v[i].first];
    }

    return ans;
}

string solveStep6(){
    // driver: alpha
    vector<string> parts = partsOf("/home/mikiyas/Desktop/mikiyas/CS assignment/HuffmanTreasureHunt/clue2/clue2_frequency_scroll.txt");
    if(parts.size() < 2){
        return "";
    }

    istringstream ss(parts[0]);
    vector<pair<int, long long>> v = {};
    int ch;
    long long f;
    while(ss>>ch>>f){
        v.push_back({ch, f});
    }

    int si = v.size();
    if(si == 0){
        return "";
    }
    if(si == 1){
        string bits = onlyBits(parts[1]);
        string ans = "";
        int len = bits.size();
        for(int i = 0 ; i < len;i++){
            ans += (char)v[0].first;
        }
        return ans;
    }

    // driver: mikiyas
    tree.clear();
    sort(v.begin(), v.end());
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

    for(int i = 0 ; i < si;i++){
        Node nd;
        nd.ch = v[i].first;
        nd.freq = v[i].second;
        nd.left = -1;
        nd.right = -1;
        tree.push_back(nd);
        pq.push({nd.freq, i});
    }

    // driver: alpha
    while(pq.size() > 1){
        pair<long long, int> p1 = pq.top();
        pq.pop();
        pair<long long, int> p2 = pq.top();
        pq.pop();

        Node parent;
        parent.ch = -1;
        parent.freq = p1.first + p2.first;
        parent.left = p1.second;
        parent.right = p2.second;

        int new_id = tree.size();
        tree.push_back(parent);
        pq.push({parent.freq, new_id});
    }

    int root = pq.top().second;
    string bits = onlyBits(parts[1]);
    int len = bits.size();
    int cur = root;
    string ans = "";

    for(int i = 0 ; i < len;i++){
        if(bits[i] == '0'){
            cur = tree[cur].left;
        }
        else{
            cur = tree[cur].right;
        }

        if((tree[cur].left == -1) && (tree[cur].right == -1)){
            ans += (char)tree[cur].ch;
            cur = root;
        }
    }

    // driver: mikiyas
    return ans;
}
string solveStep7()  { /* s7_freq.txt            */ return ""; }
string solveStep8()  { /* clue3_tree_map.txt     (in clue3.zip) */ return ""; }
string solveStep9()  { /* s9_bits.txt            */ return ""; }
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char** argv) {
    if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    int step = atoi(argv[1]);
    string answer;
    switch (step) {
        case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
        case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
        case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
        case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
        case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
        case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
        default: cout << "Steps are 1-12\n"; return 0;
    }
    cout << "Step " << step << " answer:\n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    return 0;
}