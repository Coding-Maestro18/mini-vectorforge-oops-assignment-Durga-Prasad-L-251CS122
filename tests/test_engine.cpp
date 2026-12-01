#include <gtest/gtest.h>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>
#include "vectorforge/engine.hpp"
using namespace std;

class EngineTest : public ::testing::Test {
protected:
    string path = "test_engine.log";
    void SetUp() override    { remove(path.c_str()); }
    void TearDown() override { remove(path.c_str()); }
    unique_ptr<VectorEngine> makeEngine(const string& metric = "l2", size_t dim = 2) {
        return make_unique<VectorEngine>(dim, make_unique<FlatIndex>(),choose_dis(metric), path);
    }
    vector<string> ids(const vector<SearchResult>& results) {
        vector<string> out;
        for (const auto& r : results) out.push_back(r.id);
        return out;
    }
};

TEST_F(EngineTest, Top3AndTop5Over25Vectors) {
    auto engine = makeEngine("l2");
    for (int i = 24; i >= 0; --i)  engine->insert("v" + to_string(i), {static_cast<double>(i), 0.0});
    ASSERT_EQ(engine->size(), 25u);
    auto top3 = engine->search({0.0, 0.0}, 3);
    EXPECT_EQ(ids(top3), (vector<string>{"v0", "v1", "v2"}));
    auto top5 = engine->search({10.2, 0.0}, 5);
    EXPECT_EQ(ids(top5), (vector<string>{"v10", "v11", "v9", "v12", "v8"}));
    EXPECT_NEAR(top5[0].distance, 0.2, 1e-9);
}

TEST_F(EngineTest, UpdateExistingId) {
    auto engine = makeEngine();
    engine->insert("a", {0.0, 0.0});
    engine->insert("b", {5.0, 5.0});
    engine->insert("a", {10.0, 10.0});
    EXPECT_EQ(engine->size(), 2u);
    auto results = engine->search({0.0, 0.0}, 1);
    ASSERT_EQ(results.size(), 1u);
    EXPECT_EQ(results[0].id, "b");
}

TEST_F(EngineTest, DeleteExistingId) {
    auto engine = makeEngine();
    engine->insert("a", {0.0, 0.0});
    engine->insert("b", {5.0, 5.0});
    EXPECT_TRUE(engine->remove("a"));
    auto results = engine->search({0.0, 0.0}, 5);
    EXPECT_EQ(engine->size(), 1u);
    EXPECT_EQ(ids(results), (vector<string>{"b"}));
}

TEST_F(EngineTest, SearchEmptyEngine) {
    auto engine = makeEngine();
    auto results = engine->search({0.0, 0.0}, 3);
    EXPECT_TRUE(results.empty());
}

TEST_F(EngineTest, SearchWithZeroK) {
    auto engine = makeEngine();
    engine->insert("a", {1.0, 2.0});
    auto results = engine->search({0.0, 0.0}, 0);
    EXPECT_TRUE(results.empty());
}

TEST_F(EngineTest, SearchWithKGreaterThanSize) {
    auto engine = makeEngine();
    engine->insert("a", {1.0, 0.0});
    engine->insert("b", {2.0, 0.0});
    auto results = engine->search({0.0, 0.0}, 10);
    EXPECT_EQ(results.size(), 2u);
}

TEST_F(EngineTest, InvalidVectorDimensions) {
    auto engine = makeEngine();
    engine->insert("valid", {1.0, 2.0});
    size_t before = engine->size();
    EXPECT_THROW(
        engine->insert("a", {1.0, 2.0, 3.0}), invalid_argument
    );
    EXPECT_THROW(
        engine->insert("b", {}), invalid_argument
    );
    EXPECT_THROW(
        engine->search({1.0}, 1), invalid_argument
    );
    EXPECT_EQ(engine->size(), before);
}

TEST_F(EngineTest, DeleteMissingId) {
    auto engine = makeEngine();
    engine->insert("a", {1.0, 2.0});
    engine->insert("b", {3.0, 4.0});
    EXPECT_FALSE(engine->remove("ghost"));
    EXPECT_EQ(engine->size(), 2u);
}

TEST_F(EngineTest, CrashRecovery) {
    vector<SearchResult> before;
    vector<double> query = {0.0, 0.0};
    {
        auto engine = makeEngine();
        engine->insert("a", {0.0, 0.0});
        engine->insert("b", {1.0, 0.0});
        engine->insert("c", {2.0, 0.0});
        engine->insert("d", {3.0, 0.0});
        engine->insert("e", {4.0, 0.0});
        engine->remove("b");
        engine->remove("d");
        before = engine->search(query, 5);
        EXPECT_EQ(engine->size(), 3u);
    }
    auto engine = makeEngine();
    EXPECT_EQ(engine->size(), 0u);
    engine->recover();
    EXPECT_EQ(engine->size(), 3u);
    auto after = engine->search(query, 5);
    ASSERT_EQ(before.size(), after.size());
    for (size_t i = 0; i < before.size(); i++) {
        EXPECT_EQ(before[i].id, after[i].id);
        EXPECT_EQ(before[i].distance, after[i].distance);
    }
}