#ifndef MY_CONSTS_H
#define MY_CONSTS_H

#define BUFFSIZE 4096
//^ @see APUEv3 3.9 I/O Efficiency,
// it seems suitable from 32 to 4096 bytes as a buffer size.
// but 32 i only performant under an environment that read ahead is enabled.
// and also 32 is too small and won't compile because of literal string length
// in a format string of snprintf's argument is usually bigger than 32.

#endif
