/**
 * Copyright (c) 2025 Rose-Hulman Institute of Technology. All Rights Reserved.
 *
 * Implementation of the memory area with several types.
 *
 * @author <Your name>
 * @date   <Date last modified>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mem.h"

// The length of the header we are using.
#define HLEN 2 * sizeof(int)

/**
 * Implementation of getmem()
 */
void *
getmem(int nc, int ni)
{
  int size = nc + sizeof(int) * (2 + ni);
  if (nc % 4 != 0) {
    size += 4 - nc % 4;
  }
  int* mem = malloc(size);
  mem[0] = nc;
  mem[1] = ni;
  if (nc > 0) {
    ((char*) mem)[8] = '\0';
  }
  return (void*) mem;
}

/**
 * Implementation of freemem()
 */
void
freemem(void *mem)
{
  free(mem);
}

/**
 * Implementation of getnc()
 */
int
getnc(void *mem)
{
  return ((int*) mem)[0];
}

/**
 * Implementation of getni()
 */
int
getni(void *mem)
{
  return ((int*) mem)[1];
}

/**
 * Implementation of getstr()
 */
char *
getstr(void *mem)
{
  return ((char*) mem) + 8;
}

/**
 * Implementation of getintptr()
 */
int *
getintptr(void *mem)
{
  int numc = getnc(mem);
  int offset = 2 + numc / 4;
  if (numc % 4 != 0) {
    offset += 1;
  }
  return ((int*) mem) + offset;
}

/**
 * Implementation of getint_at()
 */
int
getint_at(void *mem, int idx, int *res)
{
  int intc = getni(mem);
  if (idx >= intc) {
    return -1;
  }
  *res = getintptr(mem)[idx];
  return 0;
}

/**
 * Implementation of setint_at()
 */
int
setint_at(void *mem, int idx, int val)
{
  int intc = getni(mem);
  if (idx >= intc) {
    return -1;
  }
  getintptr(mem)[idx] = val;
  return 0;
}

/**
 * Implementation of cpstr()
 */
size_t
cpstr(void *mem, const char *str, size_t len)
{
  int numc = getnc(mem);
  if (len > numc) {
    len = numc - 1;
  }
  memcpy(getstr(mem), str, len);
  getstr(mem)[len] = '\0';
  return len + 1;
}
