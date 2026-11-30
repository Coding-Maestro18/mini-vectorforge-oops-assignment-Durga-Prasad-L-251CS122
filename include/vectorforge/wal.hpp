#pragma once
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

enum class Op {Insert, Delete};

struct LogEntry {
    std::uint64_t seq;
    Op op;
    std::string id;
    std::vector<double> values;
};

class WriteAheadLog {
    std::string path_;
    std::ofstream out_;
    std::uint64_t next_seq_ = 1;
public:
    explicit WriteAheadLog(const std::string& path);
    WriteAheadLog(const WriteAheadLog&) = delete;
    WriteAheadLog& operator=(const WriteAheadLog&) = delete;
    void appendInsert(const std::string& id, const std::vector<double>& values);
    void appendDelete(const std::string& id);
    std::vector<LogEntry> readAll() const;
};