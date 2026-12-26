/* SPDX-License-Identifier: MIT */
#ifndef BRASSYN_MANIFEST_H
#define BRASSYN_MANIFEST_H
typedef struct { char id[33], version[25], payload[65], sha[65]; } Package;
int brassyn_read_manifest(const char *path,Package *pkg);
int brassyn_sha256_file(const char *path,char out[65]);
#endif
