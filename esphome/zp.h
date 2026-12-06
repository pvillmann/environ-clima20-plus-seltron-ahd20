#pragma once
// Zeitprogramm-Kodierung COSMO CWR7 / Seltron AHD20: 6 Register je Tag, 96 Bit = Viertelstunden,
// Bytes je Register getauscht, Bit 0 = früheste Viertelstunde, 1 = Tag.
#include <string>
#include <cstdio>
#include <cstdint>

// "07:00-23:00" oder "05:00-07:30,13:30-22:00"; "" = ganzer Tag Nacht. Nur 15-min-Raster, Ende bis 24:00.
inline bool zp_encode(const std::string &s, uint16_t out[6]) {
  uint8_t slot[96] = {0};
  size_t i = 0;
  while (i < s.size()) {
    int h1, m1, h2, m2, n = 0;
    if (sscanf(s.c_str() + i, " %d:%d - %d:%d%n", &h1, &m1, &h2, &m2, &n) != 4) return false;
    int a = h1 * 60 + m1, b = h2 * 60 + m2;
    if (m1 % 15 || m2 % 15 || m1 > 45 || m2 > 45 || a < 0 || b > 1440 || a >= b) return false;
    for (int q = a / 15; q < b / 15; q++) slot[q] = 1;
    i += n;
    while (i < s.size() && (s[i] == ',' || s[i] == ' ')) i++;
  }
  for (int r = 0; r < 6; r++) {
    uint16_t x = 0;
    for (int k = 0; k < 16; k++) if (slot[r * 16 + k]) x |= (1u << k);
    out[r] = (uint16_t) ((x >> 8) | (x << 8));
  }
  return true;
}

inline std::string zp_decode(const uint16_t in[6]) {
  std::string res;
  int start = -1;
  for (int q = 0; q <= 96; q++) {
    bool on = false;
    if (q < 96) { uint16_t x = (uint16_t) ((in[q / 16] >> 8) | (in[q / 16] << 8)); on = (x >> (q % 16)) & 1; }
    if (on && start < 0) start = q;
    if (!on && start >= 0) {
      char b[16];
      snprintf(b, sizeof(b), "%s%02d:%02d-%02d:%02d", res.empty() ? "" : ",", start / 4, start % 4 * 15, q / 4, q % 4 * 15);
      res += b; start = -1;
    }
  }
  return res.empty() ? "-" : res;
}
