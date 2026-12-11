#include "data_state.h"
namespace data{
    void dataState(int lastState){ // data state disabled, refer to data_state.h
        states::updateState(1, 0); // returns back to sleep immediately 
    }
}