#include "../include/FirFilter.h"

//static float firImpulseResponse[firFilterLength] = {0.1f,0.1f,0.1f,0.1f,0.1f,0.1f,0.1f,0.1f,0.1f,0.1f};
//static float firImpulseResponse[firFilterLength] = {0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f,0.05f};
static float firImpulseResponse[firFilterLength] = {0.2f,0.2f,0.2f,0.2f,0.2f};

void firFilterInit(FirFilter *fir){
    for(unsigned char i=0;i<firFilterLength;i++){
        fir->buf[i] = 0.0f;
    }

    fir->bufIndex = 0;
    fir->out = 0.0f;
}


float firFilterUpdate(FirFilter *fir,float inp){
    fir->buf[fir->bufIndex] = inp;
    fir->bufIndex++;
    if(fir->bufIndex==firFilterLength){
        fir->bufIndex = 0;
    }
    fir->out = 0.0f;

    unsigned char sumIndex = fir->bufIndex;
    for(unsigned char i=0; i<firFilterLength;i++){
        if(sumIndex>0){
            sumIndex--;
        }
        else{
            sumIndex = firFilterLength-1;
        }

        fir->out += firImpulseResponse[i]*fir->buf[sumIndex];
    }
    return fir->out;

}




