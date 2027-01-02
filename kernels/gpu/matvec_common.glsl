 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 

layout(local_size_x = 32) in;
shared float partial[32];

layout(push_constant) uniform PC {
    uint cols; uint rows; uint col_off; uint row_off; uint accumulate;
    uint row_base;
} pc;

 
 
void matvec_store(float sum, uint row) {
    uint lane = gl_LocalInvocationID.x;
    partial[lane] = sum;
    barrier();
    for (uint step = 16u; step > 0u; step >>= 1) {
        if (lane < step) partial[lane] += partial[lane + step];
        barrier();
    }
    if (lane == 0u) {
        uint slot = pc.row_off + pc.row_base + row;
        if (pc.accumulate != 0u) y[slot] += partial[0];
        else y[slot] = partial[0];
    }
}
