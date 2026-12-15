#include "../src/m2.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>

static bool nearly(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

static void testNormUrgency() {
    assert(nearly(m2_normUrgency(0.0, 0.0, 24.0), 0.0));
    assert(nearly(m2_normUrgency(24.0, 0.0, 24.0), 100.0));
    assert(nearly(m2_normUrgency(12.0, 0.0, 24.0), 50.0));
    assert(nearly(m2_normUrgency(6.0, 0.0, 24.0), 25.0));
    assert(nearly(m2_normUrgency(9.0, 9.0, 9.0), 50.0)); // zero range
    std::cout << "[PASS] M2 urgency normalization (min/max/mid/zero-range)\n";
}

static void testKategoriRisiko() {
    double s=0;
    assert(m2_scoreRisiko("sangat rendah", s) && nearly(s, 0.0));
    assert(m2_scoreRisiko("rendah", s) && nearly(s, 25.0));
    assert(m2_scoreRisiko("sedang", s) && nearly(s, 50.0));
    assert(m2_scoreRisiko("tinggi", s) && nearly(s, 75.0));
    assert(m2_scoreRisiko("sangat tinggi", s) && nearly(s, 100.0));
    assert(!m2_scoreRisiko("ekstrem", s));
    assert(!m2_scoreRisiko("", s));
    std::cout << "[PASS] M2 risk category mapping + unknown/empty rejected\n";
}

static void testManualCalculation() {
    // skorA=100, skorB=80; durasi=12 (min0,max24 ->50); sedang=50; rentan=500 (0..1000 ->50)
    M2Result r = calculateM2(100.0, 80.0, 12.0, "sedang", 500.0, 0.0, 24.0, 0.0, 1000.0);
    assert(r.valid);
    assert(nearly(r.skorDurasi, 50.0));
    assert(nearly(r.skorPaparan, 0.5*((100.0+80.0)/2.0) + 0.5*50.0)); // 70
    assert(nearly(r.skorRisiko, 50.0));
    assert(nearly(r.skorRentan, 50.0));
    assert(nearly(r.m2, 0.40*70.0 + 0.35*50.0 + 0.25*50.0)); // 55.5
    std::cout << "[PASS] M2 manual calculation & bobot 40/35/25\n";
}

static void testExtremes() {
    M2Result low = calculateM2(0.0, 0.0, 0.0, "sangat rendah", 0.0, 0.0, 24.0, 0.0, 1000.0);
    assert(low.valid && nearly(low.m2, 0.0));
    M2Result high = calculateM2(100.0, 100.0, 24.0, "sangat tinggi", 1000.0, 0.0, 24.0, 0.0, 1000.0);
    assert(high.valid && nearly(high.m2, 100.0));
    std::cout << "[PASS] M2 valid extreme low/high\n";
}

static void testZeroDivision() {
    M2Result r = calculateM2(50.0, 50.0, 7.0, "tinggi", 42.0, 7.0, 7.0, 42.0, 42.0);
    assert(r.valid);
    assert(nearly(r.skorDurasi, 50.0));
    assert(nearly(r.skorRentan, 50.0));
    assert(nearly(r.m2, 0.40*50.0 + 0.35*75.0 + 0.25*50.0)); // 56.25
    std::cout << "[PASS] M2 zero-range handled (score=50)\n";
}

static void testInvalidEmpty() {
    double nan = std::numeric_limits<double>::quiet_NaN();
    M2Result badCat = calculateM2(50.0, 50.0, 1.0, "pabrik", 10.0, 0.0, 24.0, 0.0, 1000.0);
    assert(!badCat.valid && badCat.m2 == 0.0);
    assert(badCat.alasan.find("tidak dikenal") != std::string::npos);
    M2Result emptyCat = calculateM2(50.0, 50.0, 1.0, "", 10.0, 0.0, 24.0, 0.0, 1000.0);
    assert(!emptyCat.valid);
    M2Result emptyDur = calculateM2(50.0, 50.0, nan, "sedang", 10.0, 0.0, 24.0, 0.0, 1000.0);
    assert(!emptyDur.valid && emptyDur.alasan.find("kosong") != std::string::npos);
    M2Result emptyRentan = calculateM2(50.0, 50.0, 1.0, "sedang", nan, 0.0, 24.0, 0.0, 1000.0);
    assert(!emptyRentan.valid);
    std::cout << "[PASS] M2 invalid/empty required indicator refused (no score)\n";
}

static void testPrecisionInternal() {
    M2Result r = calculateM2(100.0/3.0, 100.0/7.0, 1.0, "tinggi", 10.0, 0.0, 3.0, 0.0, 20.0);
    double expDur = 100.0/3.0;
    double expPap = 0.5*((100.0/3.0 + 100.0/7.0)/2.0) + 0.5*expDur;
    double expM2 = 0.40*expPap + 0.35*75.0 + 0.25*50.0;
    assert(nearly(r.m2, expM2));
    std::cout << "[PASS] M2 internal precision kept\n";
}

int main() {
    testNormUrgency();
    testKategoriRisiko();
    testManualCalculation();
    testExtremes();
    testZeroDivision();
    testInvalidEmpty();
    testPrecisionInternal();
    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
