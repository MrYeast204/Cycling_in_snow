#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

/* Regular expression matching */
#include "remimu.h"

#define READBLOCK 256
#define MAX_STR 256

/* Returns entire contents of a file as a null-terminated string.
   The file must not contain any nulls itself. The array has been
   allocated using malloc/realloc and needs to be freed with free()
   by the caller. */
char *read_file(char *filename) {
    int used=0, alloced=READBLOCK;
    char *outp=malloc(READBLOCK);
    FILE *fin=fopen(filename,"r");

    assert(outp);
    assert(fin);

    while(!feof(fin)) {
        /* Attempt to read READBLOCK much into the array */
        if(alloced-used<READBLOCK) {
            alloced*=2;
            outp=realloc(outp,alloced);
        }
        int n_read=fread(outp+used,1,READBLOCK,fin);
        assert(n_read>0 && !ferror(fin));
        /* Update the array length with actual read */
        used+=n_read;
    }
    /* Clean up any excessive allocation. We know it is text,
       so to be safe we null-terminate it. */
    outp=realloc(outp,used+1);
    outp[used]='\0';
    return outp;
}

/* Representation of a coordinate */
typedef struct {
    double lat;
    double lon;
} point;

/* Representation of a bike path segment. */
typedef struct {
    point from;
    point to;
} bike_path;

/* Given an input CSV file read into memory, produce an array of bike paths */
bike_path *process_paths(char *data,int *n_entries) {
    bike_path *entries;
    int last_match=0;

    /* regex for the four floats we're extractin for each segment */
    char *regex=".*?(\\d+.\\d+),(\\d+.\\d+),(\\d+.\\d+),(\\d+.\\d+)";

    /* We are extracting "coordinates" sections, count them */
    *n_entries=regex_quick_count(regex,data);

    /* Allocate room for the trees */
    entries=malloc(sizeof(bike_path)*(*n_entries));

    for(int i=0; i<*n_entries; i++) {
        char *lat1, *lon1, *lat2, *lon2;

        /* Extract a chunk of 4 floating point numbers */
        last_match=regex_quick(
            regex,
            data,
            last_match+1,
            4,
            &lat1,
            &lon1,
            &lat2,
            &lon2);
        entries[i].from.lat=atof(lat1);
        entries[i].from.lon=atof(lon1);
        entries[i].to.lat=atof(lat2);
        entries[i].to.lon=atof(lon2);
    }

    return entries;
}

int main(int argc, char **argv) {
    assert(argc==2);
    int how_many;

    char *data=read_file(argv[1]);

    bike_path *paths=process_paths(data,&how_many);
    free(data);

    for(int i=0; i<how_many; i++) {
        printf("Segment %5d: [(%f, %f), (%f, %f)]\n",
            i,
            paths[i].from.lat,
            paths[i].from.lon,
            paths[i].to.lat,
            paths[i].to.lon);
    }
    free(paths);
}
