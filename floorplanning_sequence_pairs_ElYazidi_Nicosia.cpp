#include <bits/stdc++.h>
#include <filesystem>
using namespace std;
namespace fs = std::filesystem;

// PARAMETERS  

double T_INIT = 1000.0;
double T_MIN  = 1e-3;
double COOLING = 0.99;
int ITER_PER_T = 5000;
bool ENABLE_ROTATION = true;
bool ENABLE_SOFT = true;

// RNG  

mt19937 rng;

// DATA STRUCTURES  

struct Block {
    int id;
    double area;
    double w, h;
    double min_w, max_w;
    double min_h, max_h;
};

struct SequencePair {
    vector<int> seq1, seq2;
    vector<int> inv1, inv2;
};

struct Placement {
    double width, height;
};

// UTILS  

double rand01() {
    return uniform_real_distribution<double>(0.0,1.0)(rng);
}

// INPUT Jairo

vector<Block> read_blocks(const fs::path &p) {
    ifstream in(p);
    vector<Block> b;
    string line;
    while (getline(in,line)) {
        if (line.empty() || line[0]=='#') continue;
        stringstream ss(line);
        Block x;
        ss >> x.id >> x.w >> x.h;
        x.area = x.w*x.h;
        x.min_w = 1;
        x.min_h = 1;
        x.max_w = x.area/x.min_h;
        x.max_h = x.area/x.min_w;
        b.push_back(x);
    }
    return b;
}

// SEQUENCE PAIR Jairo

void update_inverse(SequencePair &sp) {
    int n = sp.seq1.size();
    for (int i = 0; i < n; i++) {
        sp.inv1[sp.seq1[i]] = i;
        sp.inv2[sp.seq2[i]] = i;
    }
}

void random_sp(SequencePair &sp, int n) {
    sp.seq1.resize(n);
    sp.seq2.resize(n);
    sp.inv1.resize(n);
    sp.inv2.resize(n);

    for (int i = 0; i < n; i++) {
        sp.seq1[i] = i;
        sp.seq2[i] = i;
    }
    shuffle(sp.seq1.begin(), sp.seq1.end(), rng);
    shuffle(sp.seq2.begin(), sp.seq2.end(), rng);
    update_inverse(sp);
}

// LONGEST PATH  Jairo

void longest_path(const vector<vector<int>> &adj, const vector<double> &weight, vector<double> &dist) {
    int n = adj.size();
    fill(dist.begin(), dist.end(), 0.0);
    // Relax edges N times to ensure the longest path is found in the DAG
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (adj[i][j])  dist[j] = max(dist[j], dist[i] + weight[i]);
            }
        }
    }
}

// EVALUATION Virginia

double evaluate(const SequencePair &sp, const vector<Block> &blocks, vector<double> *X, vector<double> *Y) {
    int n = blocks.size();
    vector<vector<int>> H(n, vector<int>(n,0));
    vector<vector<int>> V(n, vector<int>(n,0));

    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++) {
            int pi1 = sp.inv1[i], pj1 = sp.inv1[j];
            int pi2 = sp.inv2[i], pj2 = sp.inv2[j];
            if (pi1 < pj1 && pi2 < pj2) H[i][j]=1;
            else if (pi1 > pj1 && pi2 > pj2) H[j][i]=1;
            else if (pi1 < pj1 && pi2 > pj2) V[j][i]=1;
            else V[i][j]=1;
        }

    vector<double> x(n), y(n), w(n), h(n);
    for (int i = 0; i < n; i++) {
        w[i] = blocks[i].w;
        h[i] = blocks[i].h;
    }

    longest_path(H, w, x);
    longest_path(V, h, y);

    double W=0, Ht=0;
    for (int i = 0; i < n; i++) {
        W = max(W, x[i] + w[i]);
        Ht = max(Ht, y[i] + h[i]);
    }

    if (X) *X = x;
    if (Y) *Y = y;

    return W * Ht;
}

// MOVES Virginia

void rotate_block(Block &b) { swap(b.w, b.h); }

void resize_block(Block &b) {
    // Use a smaller range for 'factor' to allow fine-tuning of shapes
    double factor = uniform_real_distribution<double>(0.8, 1.25)(rng);
    double new_w = b.w * factor;
    
    // Clamp the new width within [min_w, max_w]
    new_w = max(b.min_w, min(b.max_w, new_w));
    
    double new_h = b.area / new_w;

    b.w = new_w;
    b.h = new_h;

    if (fabs(b.w * b.h - b.area) > 1e-6)    cout << "AREA VIOLATION on block " << b.id << endl;

}

void random_move(SequencePair &sp, vector<Block> &blocks) {
    int n = blocks.size();
    int a = rng() % n;
    int b = rng() % n;
    
    // 60% chance to swap sequences, 20% to rotate, 20% to resize
    double prob = rand01();
    
    if (prob < 0.2) swap(sp.seq1[a], sp.seq1[b]);
    else if (prob < 0.4) swap(sp.seq2[a], sp.seq2[b]);
    else if (prob < 0.6) { swap(sp.seq1[a], sp.seq1[b]); swap(sp.seq2[a], sp.seq2[b]); }
    else if (prob < 0.8 && ENABLE_ROTATION) rotate_block(blocks[a]);
    else if (prob < 1.0 && ENABLE_SOFT) resize_block(blocks[a]);
    else {
        // Fallback move if rotation/soft are disabled
        swap(sp.seq1[a], sp.seq1[b]);
    }
    update_inverse(sp);
}

// MAIN  

int main(int argc, char **argv) {

    // Jairo
    for (int i=1;i<argc;i++) {
        string a=argv[i];
        if (a=="--rotate") ENABLE_ROTATION=atoi(argv[++i]);
        else if (a=="--soft") ENABLE_SOFT=atoi(argv[++i]);
    }

    rng.seed(1);
    fs::create_directory("output");

    for (auto &e: fs::directory_iterator("input")) {
        if (e.path().extension()!=".txt") continue;

        auto blocks = read_blocks(e.path());
        int n = blocks.size();

        SequencePair sp;

        fs::path sp_file = fs::path("input/seq_pairs") / e.path().filename();

        if (fs::exists(sp_file)) {
            sp.seq1.resize(n);
            sp.seq2.resize(n);
            sp.inv1.resize(n);
            sp.inv2.resize(n);

            // load sequence pair
            ifstream in(sp_file);
            for (int i = 0; i < n; i++) in >> sp.seq1[i];
            for (int i = 0; i < n; i++) in >> sp.seq2[i];
            in.close();

            update_inverse(sp);

        } else {
            // generate and save sequence pair
            random_sp(sp, n);

            ofstream out(sp_file);
            for (int i = 0; i < n; i++)
                out << sp.seq1[i] << (i + 1 < n ? ' ' : '\n');
            for (int i = 0; i < n; i++)
                out << sp.seq2[i] << (i + 1 < n ? ' ' : '\n');
            out.close();

        }

        vector<double> x,y;
        double curr = evaluate(sp,blocks,nullptr,nullptr);
        double best = curr;

        SequencePair best_sp = sp;
        vector<Block> best_blocks = blocks;

        string base = e.path().stem().string();
        string tag = base+"_r"+to_string(ENABLE_ROTATION)+"_s"+to_string(ENABLE_SOFT);

        ofstream csv("output/"+tag+".csv");
        csv<<"iteration,best_area\n";

        // Virginia
        int iter=0;
        double T=T_INIT;
        while (T>T_MIN) {
            for (int it=0;it<ITER_PER_T;it++) {
                auto sp_b=sp; auto bl_b=blocks;
                random_move(sp,blocks);
                double next=evaluate(sp,blocks,nullptr,nullptr);
                double d=next-curr;
                if (d<0 || rand01()<exp(-d/T)) {
                    curr=next;
                    if (curr<best) {
                        best=curr;
                        best_sp=sp;
                        best_blocks=blocks;
                    }
                } else {
                    sp=sp_b; blocks=bl_b;
                }
                csv<<iter++<<","<<best<<"\n";
            }
            T*=COOLING;
        }
        csv.close();

        evaluate(best_sp,best_blocks,&x,&y);
        ofstream fp("output/"+tag+"_floorplan.csv");
        fp<<"id,x,y,w,h\n";
        for (int i=0;i<n;i++)   fp<<i<<","<<x[i]<<","<<y[i]<<","<<best_blocks[i].w<<","<<best_blocks[i].h<<"\n";
        fp.close();

        cout<<"Finished "<<e.path().filename()<<" best area="<<best<<"\n";
    }
}
