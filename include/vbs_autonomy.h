#ifndef VBS_AUTONOMY_H
#define VBS_AUTONOMY_H

#include "vbs_block.h"

 




double vbs_autonomous_train(vbs_block_t *b, const int *pattern,
                            int pattern_len, double target_loss,
                            int max_epochs);

#endif  
