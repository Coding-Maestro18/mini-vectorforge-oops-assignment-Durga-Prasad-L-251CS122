#include<../include/vectorforge/wal.hpp>
#include<sstream>
#include<iomanip>
#include<stdexcept>
using namespace std;

WriteAheadLog::WriteAheadLog(const string& path) : path_(path) {
    vector<LogEntry> existing = readAll();
    if (!existing.empty()) next_seq_ = existing.back().seq + 1;
    out_.open(path_, ios::app);
    if (!out_) throw runtime_error("Cannot open log file: " + path_);
    out_ << setprecision(17);
}

void WriteAheadLog::appendInsert(const string& id, const vector<double>& values) {
    out_ << next_seq_ << " INSERT " << id;
    for (double v : values) out_ << ' ' << v;
    out_ << '\n';
    out_.flush();
    if (!out_) throw runtime_error("Failed to write to log");
    ++next_seq_;
}

void WriteAheadLog::appendDelete(const string& id) {
    out_ << next_seq_ << " DELETE " << id << '\n';
    out_.flush();
    if (!out_) throw runtime_error("Failed to write to log");
    ++next_seq_;
}

vector<LogEntry> WriteAheadLog::readAll() const {
    vector<LogEntry> entries;
    ifstream in(path_);
    if (!in) return entries;

    string line;
    while (getline(in, line)) {
        istringstream ss(line);
        LogEntry e;
        string opText;
        if (!(ss >> e.seq >> opText >> e.id)) continue;
        if (opText == "INSERT")      e.op = Op::Insert;
        else if (opText == "DELETE") e.op = Op::Delete;
        else continue;
        double x;
        while (ss >> x) e.values.push_back(x);
        if (e.op == Op::Insert && e.values.empty()) continue;
        entries.push_back(e);
    }
    return entries;
}
