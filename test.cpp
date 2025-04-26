// RefDataCache using Structs with SBE-Compatible Memory Layout
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <optional>
#include <functional>
#include <cstring>

#pragma pack(push, 1)
struct AccountRaw {
    uint32_t accountId;
    uint32_t tradingGroupId;
    char name[16]; // Fixed-length name
};

struct TradingGroupRaw {
    uint32_t groupId;
    char name[16]; // Fixed-length name
};
#pragma pack(pop)

class AccountWrapper {
public:
    AccountWrapper(const char* buffer, size_t length) {
        if (length != sizeof(AccountRaw)) {
            throw std::runtime_error("Invalid Account buffer length");
        }
        std::memcpy(&raw_, buffer, sizeof(AccountRaw));
    }

    const AccountRaw& raw() const { return raw_; }

private:
    AccountRaw raw_;
};

class TradingGroupWrapper {
public:
    TradingGroupWrapper(const char* buffer, size_t length) {
        if (length != sizeof(TradingGroupRaw)) {
            throw std::runtime_error("Invalid TradingGroup buffer length");
        }
        std::memcpy(&raw_, buffer, sizeof(TradingGroupRaw));
    }

    const TradingGroupRaw& raw() const { return raw_; }

private:
    TradingGroupRaw raw_;
};

template<typename T, typename KeyType>
class Table {
public:
    using KeyExtractor = std::function<KeyType(const T&)>;

    Table(KeyExtractor keyFn) : getKey_(keyFn) {}

    void insert(const T& obj) {
        KeyType key = getKey_(obj);
        auto it = index_.find(key);
        if (it != index_.end()) {
            data_[it->second] = obj;
        } else {
            index_[key] = data_.size();
            data_.push_back(obj);
        }
    }

    std::optional<T> lookup(const KeyType& key) const {
        auto it = index_.find(key);
        if (it != index_.end()) {
            return data_[it->second];
        }
        return std::nullopt;
    }

    const std::vector<T>& rows() const { return data_; }

private:
    std::vector<T> data_;
    std::unordered_map<KeyType, size_t> index_;
    KeyExtractor getKey_;
};

class RefDataCache {
public:
    RefDataCache()
        : accounts_([](const AccountWrapper& a) { return a.raw().accountId; }),
          tradingGroups_([](const TradingGroupWrapper& g) { return g.raw().groupId; }) {}

    void insertAccount(const char* buffer, size_t length) {
        accounts_.insert(AccountWrapper(buffer, length));
    }

    void insertTradingGroup(const char* buffer, size_t length) {
        tradingGroups_.insert(TradingGroupWrapper(buffer, length));
    }

    std::optional<AccountWrapper> lookupAccount(uint32_t id) const {
        return accounts_.lookup(id);
    }

    std::optional<TradingGroupWrapper> lookupTradingGroup(uint32_t id) const {
        return tradingGroups_.lookup(id);
    }

    std::optional<std::pair<AccountWrapper, TradingGroupWrapper>> joinAccountToTradingGroup(uint32_t accountId) const {
        auto accountOpt = lookupAccount(accountId);
        if (!accountOpt) return std::nullopt;

        uint32_t tgId = accountOpt->raw().tradingGroupId;
        auto groupOpt = lookupTradingGroup(tgId);
        if (!groupOpt) return std::nullopt;

        return std::make_pair(*accountOpt, *groupOpt);
    }

private:
    Table<AccountWrapper, uint32_t> accounts_;
    Table<TradingGroupWrapper, uint32_t> tradingGroups_;
};

int main() {
    RefDataCache cache;

    // Example fixed-size buffers matching struct layout
    const AccountRaw acc1 = {1001, 1, "Alpha"};
    const AccountRaw acc2 = {1002, 2, "Beta"};
    const TradingGroupRaw tg1 = {1, "Equities"};
    const TradingGroupRaw tg2 = {2, "Derivatives"};

    cache.insertTradingGroup(reinterpret_cast<const char*>(&tg1), sizeof(tg1));
    cache.insertTradingGroup(reinterpret_cast<const char*>(&tg2), sizeof(tg2));
    cache.insertAccount(reinterpret_cast<const char*>(&acc1), sizeof(acc1));
    cache.insertAccount(reinterpret_cast<const char*>(&acc2), sizeof(acc2));

    auto result = cache.joinAccountToTradingGroup(1001);
    if (result) {
        std::cout << "Account " << result->first.raw().name
                  << " belongs to group: " << result->second.raw().name << "\n";
    } else {
        std::cout << "Join failed.\n";
    }

    return 0;
}
