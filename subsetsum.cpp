#include <iostream>
#include <unordered_map>
#include <string>
#include <chrono>
#include <thread>
using namespace std;




class TTLCache {
    struct Entry {
        string value;
        long long expiresAt;
    };
    unordered_map<string, Entry> store;
    int defaultTTL;

public:
    TTLCache(int ttlMs) : defaultTTL(ttlMs) {}

    void set(string key, string value, int ttl = -1) {
        if (ttl == -1) ttl = defaultTTL;
        long long now = chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now().time_since_epoch()).count();
        store[key] = {value, now + ttl};
    }

    string get(string key) {
        long long now = chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now().time_since_epoch()).count();
        if (store.find(key) == store.end()) return "NOT_FOUND";
        if (now > store[key].expiresAt) {
            store.erase(key);
            return "EXPIRED";
        }
        return store[key].value;
    }

    void del(string key) {
        store.erase(key);
    }
};

int main() {
    TTLCache cache(2000); // default 2 sec TTL

    cache.set("foo", "bar");
    cout << cache.get("foo") << "\n"; // bar

    this_thread::sleep_for(chrono::milliseconds(2100));
    cout << cache.get("foo") << "\n"; // EXPIRED

    cache.set("a", "123", 5000);
    cout << cache.get("a") << "\n"; // 123
}
