#include "../src/m1.h"

#include <cassert>
#include <cmath>
#include <iostream>

static bool nearly(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

static void testNormUrgency() {
    assert(nearly(m1_normUrgency(0.0, 0.0, 500.0), 0.0));
    assert(nearly(m1_normUrgency(500.0, 0.0, 500.0), 100.0));
    assert(nearly(m1_normUrgency(250.0, 0.0, 500.0), 50.0));
    assert(nearly(m1_normUrgency(125.0, 0.0, 500.0), 25.0));
    assert(nearly(m1_normUrgency(375.0, 0.0, 500.0), 75.0));
    assert(nearly(m1_normUrgency(123.456, 100.0, 100.0), 50.0)); // max==min
    std::cout << "[PASS] M1 urgency normalization (min/max/mid/zero-range)\n";
}

static void testKategoriMapping() {
    double s=0;
    assert(m1_scoreLokasi("jalan", s) && nearly(s, 75.0));
    assert(m1_scoreLokasi("industri", s) && nearly(s, 100.0));
    assert(m1_scoreLokasi("permukiman", s) && nearly(s, 60.0));
    assert(m1_scoreLokasi("taman", s) && nearly(s, 25.0));
    assert(!m1_scoreLokasi("pabrik", s));
    assert(!m1_scoreLokasi("", s));
    std::cout << "[PASS] M1 kategori mapping + unknown/empty rejected\n";
}

static void testManualCalculation() {
    // A: min=0 max=500; B: min=0 max=300; record A=250 (50), B=150 (50), lokasi=industri (100)
    M1Result r = calculateM1(250.0, 150.0, "industri", 0.0, 500.0, 0.0, 300.0);
    assert(r.valid);
    assert(nearly(r.skorA, 50.0));
    assert(nearly(r.skorB, 50.0));
    assert(nearly(r.skorLokasi, 100.0));
    assert(nearly(r.m1, 0.50*50.0 + 0.30*50.0 + 0.20*100.0)); // 65
    // contoh lain: jalan, A=max/B=min
    M1Result r2 = calculateM1(500.0, 0.0, "jalan", 0.0, 500.0, 0.0, 300.0);
    assert(nearly(r2.m1, 0.50*100.0 + 0.30*0.0 + 0.20*75.0)); // 65
    std::cout << "[PASS] M1 manual calculation & bobot 50/30/20\n";
}

static void testMinMaxEdges() {
    M1Result minR = calculateM1(0.0, 0.0, "taman", 0.0, 500.0, 0.0, 300.0);
    assert(nearly(minR.m1, 0.50*0.0 + 0.30*0.0 + 0.20*25.0)); // 5
    M1Result maxR = calculateM1(500.0, 300.0, "industri", 0.0, 500.0, 0.0, 300.0);
    assert(nearly(maxR.m1, 0.50*100.0 + 0.30*100.0 + 0.20*100.0)); // 100
    M1Result zeroRange = calculateM1(123.0, 77.0, "permukiman", 100.0, 100.0, 50.0, 50.0);
    assert(nearly(zeroRange.skorA, 50.0));
    assert(nearly(zeroRange.skorB, 50.0));
    assert(nearly(zeroRange.m1, 0.50*50.0 + 0.30*50.0 + 0.20*60.0)); // 52
    std::cout << "[PASS] M1 edge min/max/zero-range\n";
}

static void testCategoryAndEmpty() {
    M1Result bad = calculateM1(250.0, 150.0, "pabrik", 0.0, 500.0, 0.0, 300.0);
    assert(!bad.valid && bad.m1 == 0.0);
    assert(bad.alasan.find("tidak dikenal") != std::string::npos);
    M1Result empty = calculateM1(250.0, 150.0, "", 0.0, 500.0, 0.0, 300.0);
    assert(!empty.valid);
    std::cout << "[PASS] M1 unknown/empty category rejected (no default score)\n";
}

static void testPrecisionInternal() {
    M1Result r = calculateM1(1.0/3.0, 1.0/7.0, "jalan", 0.0, 1.0, 0.0, 1.0);
    double expected = 0.50 * (100.0/3.0) + 0.30 * (100.0/7.0) + 0.20 * 75.0;
    assert(nearly(r.m1, expected));
    assert(!nearly(r.m1, std::floor(r.m1*100.0+0.5)/100.0)); // internal tidak dibulatkan ke 2 desimal
    std::cout << "[PASS] M1 internal precision kept (no premature rounding)\n";
}

int main(){
    testNormUrgency();
    testKategoriMapping();
    testManualCalculation();
    testMinMaxEdges();
    testCategoryAndEmpty();
    testPrecisionInternal();
    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
