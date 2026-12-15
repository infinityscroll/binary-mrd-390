// Binary 3 x 5 linear full-distance codes. C++17, no input files.
// Bits 5j through 5j+4 give column j. All shifts are over unsigned integers.
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using Mat = std::uint32_t;
constexpr Mat I = 0x1041041u;
constexpr std::uint64_t GL = 9999360, G = 168;

Mat apply(Mat a, Mat v) {
    Mat z = 0;
    for (unsigned j = 0; j < 5; ++j) if ((v >> j) & 1u) z ^= a >> (5*j);
    return z & 31u;
}
Mat mul(Mat a, Mat b) {
    Mat z = 0;
    for (unsigned j = 0; j < 5; ++j) z |= apply(a,b >> (5*j)) << (5*j);
    return z;
}
Mat inverse(Mat a) {
    Mat b = 0;
    for (Mat v = 1; v < 32; ++v)
        for (unsigned j = 0; j < 5; ++j)
            if (apply(a,v) == (1u<<j)) b |= v << (5*j);
    assert(mul(a,b) == I);
    return b;
}
bool full(Mat a) {
    Mat cols[5] = {};
    for (int i = 0; i < 5; ++i, a >>= 5) {
        Mat x = a & 31u;
        for (int j = 0; j < 5; ++j) if ((x >> j) & 1u) {
            if (!cols[j]) { cols[j] = x; break; }
            x ^= cols[j];
        }
        if (!x) return false;
    }
    return true;
}
Mat basis(Mat a, Mat v) {
    Mat t = 0;
    for (unsigned j = 0; j < 5; ++j, v = apply(a,v)) t |= v << (5*j);
    return t;
}
// Is (a,b) conjugate to (m,n)? The first basis vector is cyclic for a.
bool same(Mat a,Mat b,Mat m,Mat n) {
    for (Mat v = 1; v < 32; ++v) {
        Mat t = basis(m,v);
        if (apply(m,t >> 20) != apply(t,a >> 20)) continue;
        if (apply(n,v) != apply(t,b)) continue;
        if (full(t) && mul(n,t) == mul(t,b)) return true;
    }
    return false;
}
int main() {
    std::vector<unsigned char> ok(1u<<25);
    std::uint64_t all = 0, labelled = 0;
    for (Mat x = 0; x < ok.size(); ++x) all += ok[x] = full(x);
    assert(all == GL);
    std::array<std::uint64_t,5> fixed = {};
    for (Mat c = 1; c < 32; c += 2) {
        Mat a = ((I<<1)&0xfffffu) | (c<<20);
        if (!ok[a^I]) continue;
        assert(ok[a]);
        std::vector<std::pair<Mat,Mat>> Z;
        for (Mat v = 1; v < 32; ++v) {
            Mat t = basis(a,v);
            if (ok[t]) { assert(mul(t,a) == mul(a,t)); Z.emplace_back(t,inverse(t)); }
        }
        std::uint64_t count = 0, classes = 0;
        Mat r = inverse(a);
        for (Mat b = 0; b < ok.size(); ++b) {
            if (!(ok[b] & ok[b^I] & ok[b^a] & ok[b^a^I])) continue;
            ++count;
            bool first = true;
            for (auto [t,u] : Z)
                if (mul(u,mul(b,t)) < b) { first = false; break; }
            if (!first) continue;
            ++classes;
            ++fixed[0];
            fixed[1] += same(a,b,a,b^I);                       // (X,Y,X+Z)
            fixed[2] += same(a,b,b,a^b);                       // (X,Z,Y+Z)
            fixed[3] += same(a,b,a^I,a^b);                     // (X,X+Y,Y+Z)
            fixed[4] += same(a,b,mul(r,b),r^I);                // (Y,Z,X+Y)
        }
        assert(GL % Z.size() == 0);
        labelled += count * (GL/Z.size());
        std::cout << c << " " << Z.size() << " " << count << " " << classes << "\n";
    }
    std::cout << "labelled " << labelled << " lower bound " << (labelled+GL*G-1)/(GL*G) << "\n";
    std::cout << "fixed";
    for (auto n : fixed) std::cout << " " << n;
    auto total = fixed[0]+21*fixed[1]+56*fixed[2]+42*fixed[3]+48*fixed[4];
    assert(total%G == 0);
    std::cout << "\nequivalence classes " << total/G << "\n";
}
