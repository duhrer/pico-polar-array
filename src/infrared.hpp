#ifndef _INFRARED_H_
#define _INFRARED_H_

#include "state.hpp"

void respond_to_ir_input(PIO pio, int rx_sm, struct state* state);

#endif /* _INFRARED_H_ */