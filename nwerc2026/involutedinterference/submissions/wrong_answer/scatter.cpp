// Four public random copies per data bit. Short messages also have one length pulse.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <optional>
#include <random>
#include <string>
#include <vector>
using namespace std;

constexpr int L = 2026, N = 250, copies = 4;
using Wave = array<uint64_t, (L+63)/64>;
using Answer = pair<string, string>;

struct Layout {
    array<array<int, copies>, N> slots;
    array<int, N> tag{};
    array<int, L> length_at{};

    explicit Layout(int seed) {
        array<int, L> positions;
        iota(positions.begin(), positions.end(), 0);
        mt19937 rng(seed);
        shuffle(positions.begin(), positions.end(), rng);
        int pos = 0;
        for (auto& group : slots)
            for (int& slot : group) slot = positions[pos++];
        // Keep the 250-bit code from the notes exactly as specified.
        for (int n = 1; n < N; ++n) {
            tag[n] = positions[pos++];
            length_at[tag[n]] = n;
        }
    }
};

int tick(int slot, int phase) { return (slot + L - phase) % L; }

void pulse(Wave& w, int t) { w[t/64] |= uint64_t(1) << (t%64); }

Wave encode(const Layout& layout, const string& s, int phase) {
    Wave w{};
    for (int i = 0; i < int(s.size()); ++i)
        if (s[i] == '1')
            for (int slot : layout.slots[i]) pulse(w, tick(slot, phase));
    if (s.size() < N) pulse(w, tick(layout.tag[s.size()], phase));
    return w;
}

struct Candidate {
    int phase, pulses;
    string data;
    Wave wave;
};

vector<Candidate> candidates(const Layout& layout, const string& signal) {
    vector<Candidate> out;
    for (int r = 0; r < L; ++r) {
        string data(N, '0');
        for (int i = 0; i < N; ++i) {
            auto slots = layout.slots[i];
            if (all_of(slots.begin(), slots.end(), [&](int p) { return signal[tick(p,r)] == '1'; }))
                data[i] = '1';
        }
        int pulses = copies * count(data.begin(), data.end(), '1');
        out.push_back({r, pulses, data, encode(layout, data, r)});
    }
    stable_sort(out.begin(), out.end(), [](const auto& a, const auto& b) { return a.pulses > b.pulses; });
    return out;
}

// Returns up to limit uncovered ticks. More than limit rules out this pair.
int missing(const Wave& seen, const Wave& a, const Wave& b, int limit, array<int,2>& where) {
    int count = 0;
    for (int i = 0; i < int(seen.size()); ++i) {
        uint64_t rest = seen[i] & ~(a[i] | b[i]);
        while (rest) {
            if (count == limit) return limit+1;
            where[count++] = 64*i + countr_zero(rest);
            rest &= rest-1;
        }
    }
    return count;
}

optional<Answer> use_tag(const Wave& seen, int t, const Layout& la, const Candidate& a,
                         const Layout& lb, const Candidate& b) {
    int n = la.length_at[(a.phase + t) % L];
    if (n == 0) return nullopt;
    string x = a.data.substr(0, n);
    Wave w = encode(la, x, a.phase);
    array<int,2> left;
    int holes = missing(seen, w, b.wave, 1, left);
    if (holes == 0) return Answer{x, b.data};
    if (holes == 1) {
        int m = lb.length_at[(b.phase + left[0]) % L];
        if (m) {
            string y = b.data.substr(0, m);
            if (missing(seen, w, encode(lb, y, b.phase), 0, left) == 0)
                return Answer{x, y};
        }
    }
    return nullopt;
}

Answer decode(const Layout& alice, const Layout& bob, const string& s) {
    Wave seen{};
    for (int i = 0; i < L; ++i) if (s[i] == '1') pulse(seen, i);
    int ones = count(s.begin(), s.end(), '1');
    auto aa = candidates(alice, s), bb = candidates(bob, s);
    for (const auto& a : aa) for (const auto& b : bb) {
        if (a.pulses + b.pulses + 2 < ones) break;
        array<int,2> left;
        int holes = missing(seen, a.wave, b.wave, 2, left);
        if (holes == 0) return {a.data, b.data};
        // With all four-copy candidates enabled, each remaining one must be
        // a length tag. Try its only two possible owners, then re-encode.
        if (holes <= 2) {
            if (auto ans = use_tag(seen, left[0], alice, a, bob, b)) return *ans;
            if (auto ans = use_tag(seen, left[0], bob, b, alice, a)) return {ans->second, ans->first};
        }
    }
    return {"0", "0"};
}

int main() {
    Layout alice(2026), bob(2027);
    string who, s;
    cin >> who >> s;
    if (who == "Carol") {
        auto [a,b] = decode(alice, bob, s);
        cout << a << '\n' << b << '\n';
    } else {
        auto w = encode(who == "Alice" ? alice : bob, s, 0);
        for (int t = 0; t < L; ++t) cout << ((w[t/64] >> (t%64)) & 1);
        cout << '\n';
    }
}
