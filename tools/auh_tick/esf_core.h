#ifndef AUH_CORE_H
#define AUH_CORE_H
typedef unsigned char Byte;
typedef unsigned U;
typedef struct {U live,peak;} Pool;
typedef struct {Byte *p; U n;} Buf;
/* mech132: surname fixes. fam/fore/old are names_name_<id> numbers; fore 0 keeps the forename. */
typedef struct {U cqi,fam,fore,old,done,units;} NameFix;
#define MAX_FIX 16
typedef struct {const char *player,*faction,*region; U turn; U nfix; NameFix fix[MAX_FIX];} Request;
#define MIB 1048576u
#define MAX_SAVE (48*MIB)
#define MAX_RAW (96*MIB)
void *reserve_bytes(Pool*,U);
void release_bytes(Pool*,void*);
int lzstream(Pool*,int encode,Byte *raw,U size,Buf *compressed);
const char *process_save(Pool*,Buf,Request*,Buf *file,Buf *expected);
const char *verify_save(Pool*,Buf,Request*,Buf expected);
int validate_inner(Pool*,Buf);
#endif
