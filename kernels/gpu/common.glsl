 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 

 
uint byte_at(uint at) {
    uint word = w_words[at >> 2];
    uint shift = (at & 3u) * 8u;
    return (word >> shift) & 0xFFu;
}

 
int sbyte_at(uint at) {
    uint raw = byte_at(at);
    return raw < 128u ? int(raw) : int(raw) - 256;
}

 
float half_at(uint at) {
    uint packed = byte_at(at) | (byte_at(at + 1u) << 8);
    return unpackHalf2x16(packed).x;
}

 
float float_at(uint at) {
    uint packed = byte_at(at) | (byte_at(at + 1u) << 8) |
                  (byte_at(at + 2u) << 16) | (byte_at(at + 3u) << 24);
    return uintBitsToFloat(packed);
}

 
 
float unpack_q8_0(uint base, uint e) {
    return half_at(base) * float(sbyte_at(base + 2u + e));
}

 
 
 
 
float unpack_q4_0(uint base, uint e) {
    float scale = half_at(base);
    uint packed = byte_at(base + 2u + (e & 15u));
    uint nibble = e < 16u ? (packed & 15u) : (packed >> 4u);
    return scale * (float(nibble) - 8.0);
}

 
 
 
float unpack_q4_1(uint base, uint e) {
    float scale = half_at(base);
    float offset = half_at(base + 2u);
    uint packed = byte_at(base + 4u + (e & 15u));
    uint nibble = e < 16u ? (packed & 15u) : (packed >> 4u);
    return scale * float(nibble) + offset;
}

 
 
 
uint field6(uint lo, uint hi, bool upper) {
    uint low_part = upper ? (lo >> 4) : (lo & 15u);
    return low_part | ((hi >> 6) << 4);
}

 
 
 
 
 
float unpack_q4k(uint base, uint e) {
    uint group = e >> 6;               
    uint within = e & 63u;             
    uint packed = byte_at(base + 16u + group * 32u + (within & 31u));
    uint nibble = within < 32u ? (packed & 15u) : (packed >> 4u);

     
    uint j = e >> 5;
    uint sc, mn;
    if (j < 4u) {
        sc = byte_at(base + 4u + j) & 63u;
        mn = byte_at(base + 8u + j) & 63u;
    } else {
        uint mid = byte_at(base + 8u + j);
        sc = field6(mid, byte_at(base + j), false);
        mn = field6(mid, byte_at(base + 4u + j), true);
    }
    float d = half_at(base);
    float dmin = half_at(base + 2u);
    return d * float(sc) * float(nibble) - dmin * float(mn);
}

 
 
 
 
 
float unpack_q6k(uint base, uint e) {
    uint half = e >> 7;                
    uint quarter = (e & 127u) >> 5;    
    uint lane = e & 31u;
    uint low_index = half * 64u + (quarter & 1u) * 32u + lane;
    uint low_shift = quarter < 2u ? 0u : 4u;
    uint low_bits = (byte_at(base + low_index) >> low_shift) & 15u;
    uint high_bits = (byte_at(base + 128u + half * 32u + lane) >> (quarter * 2u)) & 3u;
    int scale = sbyte_at(base + 192u + half * 8u + quarter * 2u + (lane >> 4));
    float d = half_at(base + 208u);
    int value = int(low_bits | (high_bits << 4)) - 32;
    return d * float(scale) * float(value);
}
