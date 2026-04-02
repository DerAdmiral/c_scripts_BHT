//
//  Copyright 2026 Andrin Azzola
//
#ifndef TYPES_H_
#define TYPES_H_

struct sstop {
    double latitude;
    char id[26];
    char name[51];
    char parent_station[26];
    double longitude;
};

#endif  // TYPES_H_
