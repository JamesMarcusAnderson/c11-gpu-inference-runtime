 






#include "vbs_scheduler.h"
#include <math.h>

float vbs_scheduler_lr(float base_lr, int epoch) {
    int blocks = epoch / 100;
    float factor = powf(0.99f, (float)blocks);
    if (factor < 0.1f) factor = 0.1f;
    return base_lr * factor;
}
