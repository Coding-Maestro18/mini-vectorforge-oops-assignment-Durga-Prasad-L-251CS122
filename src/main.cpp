#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "vectorforge/engine.hpp"
using namespace std;

int main(int argc, char* argv[]) {
    unique_ptr<VectorEngine> engine;
    try {
        size_t dim    = argc > 1 ? std::stoul(argv[1]) : 3;
        string metric = argc > 2 ? argv[2] : "l2";
        string path   = argc > 3 ? argv[3] : "vector_forge.log";
        engine = make_unique<VectorEngine>(dim, make_unique<FlatIndex>(), choose_dis(metric), path);
    }
    catch (const exception& e) {
        cerr << e.what()<<endl<<"Usage: vector_forge [dim] [l2|cosine|dot] [logfile]" <<endl;
        return 1;
    }

    string line;
    while (getline(cin, line)) {
        istringstream ss(line);
        string cmd;
        if (!(ss >> cmd)) continue;
        try {
            if (cmd == "INSERT") {
                string id;
                vector<double> values;
                double x;
                ss >> id;
                while (ss >> x) values.push_back(x);
                engine->insert(id, values);
                cout << "OK" <<endl;
            }
            else if (cmd == "DELETE") {
                string id;
                if (!(ss >> id)) { cout << "ERROR Missing id" <<endl; continue; }
                if (engine->remove(id)) cout << "OK" <<endl;
                else cout<< "NOT FOUND" << endl;
            }
            else if (cmd == "SEARCH") {
                size_t k;
                if (!(ss >> k)) { cout << "ERROR: Missing k"<<endl ; continue; }
                vector<double> query;
                double x;
                while (ss >> x) query.push_back(x);
                for (const auto& [id, distance] : engine->search(query, k))
                    cout << id << " " << distance << '\n';
            }
            else if (cmd == "RECOVER") {
                engine->recover();
                cout<<engine->size()<<endl;
            }
            else if (cmd == "QUIT") {
                break;
            }
            else {
                cout << "ERROR: Unknown Command"<<endl;
            }
        } catch (const std::exception& e) {
            cout << "ERROR: " << e.what() << '\n';
        }
    }
}