#include "bigWig.h"
#include <stdio.h>

//Write 3 intervals, then check the minimum and maximum in the header of the resulting file.
static int check(char *fname, const float *values, double min, double max) {
    char *chroms[] = {"1"};
    const char *chromsUse[] = {"1", "1", "1"};
    uint32_t chrLens[] = {1000}, starts[] = {0, 100, 200}, ends[] = {100, 200, 300};
    int rv;
    bigWigFile_t *fp = bwOpen(fname, NULL, "w");

    if(!fp) return 1;
    if(bwCreateHdr(fp, 10)) goto error;
    fp->cl = bwCreateChromList((const char* const*) chroms, chrLens, 1);
    if(!fp->cl) goto error;
    if(bwWriteHdr(fp)) goto error;
    if(bwAddIntervals(fp, chromsUse, starts, ends, values, 3)) goto error;
    bwClose(fp);

    fp = bwOpen(fname, NULL, "r");
    if(!fp) return 1;
    rv = (fp->hdr->minVal != min || fp->hdr->maxVal != max);
    if(rv) fprintf(stderr, "Expected %f to %f, but the header says %f to %f\n", min, max, fp->hdr->minVal, fp->hdr->maxVal);
    bwClose(fp);
    return rv;

error:
    bwClose(fp);
    return 1;
}

int main(int argc, char *argv[]) {
    const float negative[] = {-3.0, -1.0, -2.0}, maximumFirst[] = {5.0, 1.0, 2.0};
    int rv = 0;

    if(argc != 2) {
        fprintf(stderr, "Usage: %s output.bw\n", argv[0]);
        return 1;
    }
    if(bwInit(1<<17) != 0) return 1;

    rv += check(argv[1], negative, -3.0, -1.0);
    rv += check(argv[1], maximumFirst, 1.0, 5.0);

    bwCleanup();
    return rv;
}
