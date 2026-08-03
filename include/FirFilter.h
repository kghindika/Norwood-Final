#ifndef FirFilter_h
#define FirFilter_h

#define firFilterLength 5


typedef struct 
{
    float buf[firFilterLength];
    unsigned char bufIndex;

    float out;
}FirFilter;

void firFilterInit(FirFilter *fir);
float firFilterUpdate(FirFilter *fir,float inp);


#endif

