// RefDataCache with Tables, Indexes, Joins, and SBE Ingestion
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <optional>
#include <functional>
#include <cstring> // for memcpy (used in mock SBE decoding)

// ========== Struct Definitions ==========

struct TradingGroup {
    uint32_t groupId;
    std::string name;
};

struct Account {
    uint32_t accountId;
    uint32_t tradingGroupId;
    std::string name;
};

// ========== Mock SBE Decoding Helpers ==========

// These simulate decoding from a raw SBE buffer
TradingGroup decodeTradingGroupFromSbe(const char* buffer, size_t length) {
    TradingGroup tg;
    memcpy(&tg.groupId, buffer, sizeof(uint32_t));
    tg.name = std::string(buffer + sizeof(uint32_t), length - sizeof(uint32_t));
    return tg;
}

Account decodeAccountFromSbe(const char* buffer, size_t length) {
    Account acc;
    memcpy(&acc.accountId, buffer, sizeof(uint32_t));
    memcpy(&acc.tradingGroupId, buffer + sizeof(uint32_t), sizeof(uint32_t));
    acc.name = std::string(buffer + 2 * sizeof(uint32_t), length - 2 * sizeof(uint32_t));
    return acc;
}

// ========== Table Template ==========

template<typename T, typename KeyType = uint32_t>
class Table {
public:
    using KeyExtractor = std::function<KeyType(const T&)>;

    Table(KeyExtractor keyFn) : getKey_(keyFn) {}

    void insert(const T& obj) {
        KeyType key = getKey_(obj);
        auto it = primaryIndex_.find(key);
        if (it != primaryIndex_.end()) {
            data_[it->second] = obj;
        } else {
            size_t index = data_.size();
            data_.push_back(obj);
            primaryIndex_[key] = index;
        }
    }

    std::optional<T> lookup(const KeyType& key) const {
        auto it = primaryIndex_.find(key);
        if (it != primaryIndex_.end()) {
            return data_[it->second];
        }
        return std::nullopt;
    }

    const std::vector<T>& rows() const { return data_; }

private:
    std::vector<T> data_;
    std::unordered_map<KeyType, size_t> primaryIndex_;
    KeyExtractor getKey_;
};

// ========== RefDataCache Class ==========

class RefDataCache {
public:
    RefDataCache()
        : accounts_([](const Account& a) { return a.accountId; }),
          tradingGroups_([](const TradingGroup& g) { return g.groupId; }) {}

    void insertAccount(const Account& a) { accounts_.insert(a); }
    void insertTradingGroup(const TradingGroup& g) { tradingGroups_.insert(g); }

    void insertAccountFromSbe(const char* buffer, size_t length) {
        Account acc = decodeAccountFromSbe(buffer, length);
        insertAccount(acc);
    }

    void insertTradingGroupFromSbe(const char* buffer, size_t length) {
        TradingGroup tg = decodeTradingGroupFromSbe(buffer, length);
        insertTradingGroup(tg);
    }

    std::optional<Account> lookupAccount(uint32_t id) const {
        return accounts_.lookup(id);
    }

    std::optional<TradingGroup> lookupTradingGroup(uint32_t id) const {
        return tradingGroups_.lookup(id);
    }

    // JOIN: Account -> TradingGroup
    std::optional<std::pair<Account, TradingGroup>> joinAccountToTradingGroup(uint32_t accountId) const {
        auto accountOpt = lookupAccount(accountId);
        if (!accountOpt) return std::nullopt;

        auto tgOpt = lookupTradingGroup(accountOpt->tradingGroupId);
        if (!tgOpt) return std::nullopt;

        return std::make_pair(*accountOpt, *tgOpt);
    }

    const std::vector<Account>& allAccounts() const { return accounts_.rows(); }
    const std::vector<TradingGroup>& allTradingGroups() const { return tradingGroups_.rows(); }

private:
    Table<Account> accounts_;
    Table<TradingGroup> tradingGroups_;
};

// ========== Example Usage ==========

int main() {
    RefDataCache cache;

    // Simulate raw SBE buffers for TradingGroups
    const char tgBuf1[] = {1, 0, 0, 0, 'E', 'q', 'u', 'i', 't', 'i', 'e', 's'};
    const char tgBuf2[] = {2, 0, 0, 0, 'D', 'e', 'r', 'i', 'v', 'a', 't', 'i', 'v', 'e', 's'};

    cache.insertTradingGroupFromSbe(tgBuf1, sizeof(tgBuf1));
    cache.insertTradingGroupFromSbe(tgBuf2, sizeof(tgBuf2));

    // Simulate raw SBE buffers for Accounts
    const char accBuf1[] = {1001, 0, 0, 0, 1, 0, 0, 0, 'A', 'l', 'p', 'h', 'a'};
    const char accBuf2[] = {1002, 0, 0, 0, 2, 0, 0, 0, 'B', 'e', 't', 'a'};
    const char accBuf3[] = {1003, 0, 0, 0, 3, 0, 0, 0, 'G', 'a', 'm', 'm', 'a'};

    cache.insertAccountFromSbe(accBuf1, sizeof(accBuf1));
    cache.insertAccountFromSbe(accBuf2, sizeof(accBuf2));
    cache.insertAccountFromSbe(accBuf3, sizeof(accBuf3));

    auto result = cache.joinAccountToTradingGroup(1001);
    if (result) {
        std::cout << "Account " << result->first.name
                  << " belongs to group: " << result->second.name << "\n";
    } else {
        std::cout << "Join failed: trading group not found\n";
    }

    auto result2 = cache.joinAccountToTradingGroup(1003);
    if (!result2) {
        std::cout << "Account 1003 join failed: trading group not found\n";
    }

    return 0;
}
