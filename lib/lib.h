#ifndef LIB_H_
#define LIB_H_

// compilers
#if defined(__clang__)
#define COMPILER_CLANG 1
#elif defined(_MSC_VER)
#define COMPILER_MSVC 1
#elif defined(__GNUC__)
#define COMPILER_GCC 1
#endif

#if !defined(COMPILER_CLANG)
#define COMPILER_CLANG 0
#endif
#if !defined(COMPILER_MSVC)
#define COMPILER_MSVC 0
#endif
#if !defined(COMPILER_GCC)
#define COMPILER_GCC 0
#endif

// operating systems
#if defined(_WIN32)
#define OS_WINDOWS 1
#elif defined(__gnu_linux__) || defined(__linux__)
#define OS_LINUX 1
#elif defined(__APPLE__) && defined(__MACH__)
#define OS_MAC 1
#else
#error This compiler/OS combo is not supported.
#endif

#if !defined(OS_WINDOWS)
#define OS_WINDOWS 0
#endif
#if !defined(OS_LINUX)
#define OS_LINUX 0
#endif
#if !defined(OS_MAC)
#define OS_MAC 0
#endif

#define OS_UNIX (OS_LINUX || OS_MAC)

// architectures
#if defined(__amd64__) || defined(__amd64) || defined(__x86_64__) ||           \
    defined(__x86_64) || defined(_M_X64) || defined(_M_AMD64)
#define ARCH_X64 1
#elif defined(i386) || defined(__i386) || defined(__i386__) || defined(_M_IX86)
#define ARCH_X86 1
#elif defined(__aarch64__) || defined(_M_ARM64)
#define ARCH_ARM64 1
#elif defined(__arm__) || defined(_M_ARM)
#define ARCH_ARM32 1
#else
#error Architecture not supported.
#endif

#if !defined(ARCH_X64)
#define ARCH_X64 0
#endif
#if !defined(ARCH_X86)
#define ARCH_X86 0
#endif
#if !defined(ARCH_ARM64)
#define ARCH_ARM64 0
#endif
#if !defined(ARCH_ARM32)
#define ARCH_ARM32 0
#endif

#define ARCH_64BIT (ARCH_X64 || ARCH_ARM64)
#define ARCH_32BIT (ARCH_X86 || ARCH_ARM32)

#if !defined(_DEFAULT_SOURCE)
#define _DEFAULT_SOURCE
#endif

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef LIBDEF
#define LIBDEF
#endif

// terminal colors
#define T_RESET "\x1b[0m"
#define T_RED "\x1b[31m"
#define T_GREEN "\x1b[32m"
#define T_YELLOW "\x1b[33m"
#define T_BLUE "\x1b[34m"
#define T_MAGENTA "\x1b[35m"
#define T_CYAN "\x1b[36m"

// compiler defines
#if COMPILER_MSVC
#include <sal.h>
#define FmtStr _Printf_format_string_
#define FmtAttr(fmt_idx, first_arg)
#else
#define FmtStr
#define FmtAttr(fmt_idx, first_arg)                                            \
  __attribute__((format(printf, fmt_idx, first_arg)))
#endif

#if COMPILER_CLANG || COMPILER_GCC
#define Pragma(x) _Pragma(#x)
#define WarningIgnoreBegin(warning)                                            \
  _Pragma("GCC diagnostic push") Pragma(GCC diagnostic ignored warning)
#define WarningIgnoreEnd _Pragma("GCC diagnostic pop")
#else
#define WarningIgnoreBegin(warning)
#define WarningIgnoreEnd
#endif

// debug macros
#if defined(__has_builtin)
#if __has_builtin(__builtin_COLUMN)
#define __COLUMN__ __builtin_COLUMN()
#endif
#endif
#ifndef __COLUMN__
#define __COLUMN__ 0
#endif

#define DebugLoc __FILE__, __LINE__, __COLUMN__

#define AssertAlways(condition, ...)                                           \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, T_RED "assert" T_RESET ": %s:%d:%d: ", DebugLoc);        \
      fprintf(stderr, __VA_ARGS__);                                            \
      fprintf(stderr, "\n  condition: " #condition "\n");                      \
      exit(1);                                                                 \
    }                                                                          \
  } while (0)

#ifdef NDEBUG
#define Assert(condition, ...) Unused(sizeof(condition))
#else
#define Assert(condition, ...) AssertAlways(condition, __VA_ARGS__)
#endif

#define Todo(...)                                                              \
  do {                                                                         \
    fprintf(stderr, T_YELLOW "todo" T_RESET ": %s:%d:%d: ", DebugLoc);         \
    fprintf(stderr, __VA_ARGS__);                                              \
    fprintf(stderr, "\n");                                                     \
    exit(1);                                                                   \
  } while (0)

#define Unreachable(...)                                                       \
  do {                                                                         \
    fprintf(stderr, T_MAGENTA "unreachable" T_RESET ": %s:%d:%d: ", DebugLoc); \
    fprintf(stderr, __VA_ARGS__);                                              \
    fprintf(stderr, "\n");                                                     \
    exit(1);                                                                   \
  } while (0)

// branch predictors
#if COMPILER_CLANG || COMPILER_GCC
#define Expect(expr, val) __builtin_expect((expr), (val))
#else
#define Expect(expr, val) (expr)
#endif

#define Likely(expr) Expect(expr, 1)
#define Unlikely(expr) Expect(expr, 0)

// base types
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef u32 b32;

typedef float f32;
typedef double f64;

// keywords
#define internal static
#define global static
#define local_persist static
#if OS_MAC
#define read_only __attribute__((section("__DATA,__const")))
#else
#define read_only __attribute__((section(".rodata")))
#endif
#if COMPILER_MSVC
#define thread_static static __declspec(thread)
#else
#define thread_static static __thread
#endif

// linked list macro helpers
#define CheckNil(nil, p) ((p) == 0 || (p) == nil)
#define SetNil(nil, p) ((p) = nil)

// singly-linked, doubly-headed lists (queues)
#define SLLQueuePush_NZ(nil, f, l, n, next)                                    \
  (CheckNil(nil, f) ? ((f) = (l) = (n), SetNil(nil, (n)->next))                \
                    : ((l)->next = (n), (l) = (n), SetNil(nil, (n)->next)))
#define SLLQueuePushFront_NZ(nil, f, l, n, next)                               \
  (CheckNil(nil, f) ? ((f) = (l) = (n), SetNil(nil, (n)->next))                \
                    : ((n)->next = (f), (f) = (n)))
#define SLLQueuePop_NZ(nil, f, l, next)                                        \
  ((f) == (l) ? (SetNil(nil, f), SetNil(nil, l)) : ((f) = (f)->next))

// singly-linked, singly-headed lists (stacks)
#define SLLStackPush_N(f, n, next) ((n)->next = (f), (f) = (n))
#define SLLStackPop_N(f, next) ((f) = (f)->next)

// singly-linked, doubly-headed list helpers
#define SLLQueuePush_N(f, l, n, next) SLLQueuePush_NZ(0, f, l, n, next)
#define SLLQueuePushFront_N(f, l, n, next)                                     \
  SLLQueuePushFront_NZ(0, f, l, n, next)
#define SLLQueuePop_N(f, l, next) SLLQueuePop_NZ(0, f, l, next)
#define SLLQueuePush(f, l, n) SLLQueuePush_NZ(0, f, l, n, next)
#define SLLQueuePushFront(f, l, n) SLLQueuePushFront_NZ(0, f, l, n, next)
#define SLLQueuePop(f, l) SLLQueuePop_NZ(0, f, l, next)

// singly-linked, singly-headed list helpers
#define SLLStackPush(f, n) SLLStackPush_N(f, n, next)
#define SLLStackPop(f) SLLStackPop_N(f, next)

// units
#define KB(n) (((u64)(n)) << 10)
#define MB(n) (((u64)(n)) << 20)
#define GB(n) (((u64)(n)) << 30)
#define TB(n) (((u64)(n)) << 40)
#define Thousand(n) ((n) * 1000)
#define Million(n) ((n) * 1000000)
#define Billion(n) ((n) * 1000000000)

// aligns
#define AlignPow2(x, b) (((x) + (b) - 1) & (~((b) - 1)))
#define AlignOf(T) _Alignof(T)

// mins, maxes, clamps
#define Min(A, B) (((A) < (B)) ? (A) : (B))
#define Max(A, B) (((A) > (B)) ? (A) : (B))
#define ClampTop(A, X) Min(A, X)
#define ClampBot(X, B) Max(X, B)
#define Clamp(A, X, B) (((X) < (A)) ? (A) : ((X) > (B)) ? (B) : (X))

// misc
#define Unused(v) ((void)(v))
#define ArrayCount(a) (sizeof(a) / sizeof((a)[0]))

// memory operations
#define MemoryZero(s, z) memset((s), 0, (z))
#define MemoryZeroStruct(s) MemoryZero((s), sizeof(*(s)))
#define MemoryZeroArray(a) MemoryZero((a), sizeof(a))
#define MemoryZeroTyped(m, c) MemoryZero((m), sizeof(*(m)) * (c))

#define MemoryCopy(dst, src, size) memmove((dst), (src), (size))
#define MemoryCopyStruct(d, s) MemoryCopy((d), (s), sizeof(*(d)))
#define MemoryCopyArray(d, s) MemoryCopy((d), (s), sizeof(d))
#define MemoryCopyTyped(d, s, c) MemoryCopy((d), (s), sizeof(*(d)) * (c))
#define MemoryCopyString(dst, s) MemoryCopy(dst, (s).ptr, (s).size)

#define MemoryMatch(a, b, z) (MemoryCompare((a), (b), (z)) == 0)
#define MemoryMatchStruct(a, b) MemoryMatch((a), (b), sizeof(*(a)))
#define MemoryMatchArray(a, b) MemoryMatch((a), (b), sizeof(a))

#define MemorySet(dst, byte, size) memset((dst), (byte), (size))
#define MemoryCompare(a, b, size) memcmp((a), (b), (size))

// memory management and arenas
LIBDEF void *reserve_memory(u64 size);
LIBDEF b32 commit_memory(void *ptr, u64 size);
LIBDEF void decommit_memory(void *ptr, u64 size);
LIBDEF void release_memory(void *ptr, u64 size);

#define ARENA_HEADER_SIZE 128
#define DEFAULT_PAGE_SIZE KB(16)

typedef struct Arena Arena;
struct Arena {
  Arena *prev;    // previous arena in chain
  Arena *current; // current arena in chain
  u64 cmt_size;
  u64 res_size;
  u64 base_pos;
  u64 pos;
  u64 cmt;
  u64 res;
  char *allocation_site_file;
  int allocation_site_line;
  char *name;
  Arena *free_last; // popped chain blocks kept for reuse
};

typedef struct ArenaParams ArenaParams;
struct ArenaParams {
  u64 reserve_size;
  u64 commit_size;
  void *optional_backing_buffer;
  char *allocation_site_file;
  int allocation_site_line;
  char *name;
};

typedef struct Temp Temp;
struct Temp {
  Arena *arena;
  u64 pos;
};

#define ARENA_DEFAULT_RESERVE_SIZE MB(64)
#define ARENA_DEFAULT_COMMIT_SIZE KB(64)

LIBDEF Arena *arena_alloc_(ArenaParams *params);

#define arena_alloc(...)                                                       \
  WarningIgnoreBegin("-Woverride-init")                                        \
      arena_alloc_(&(ArenaParams){.reserve_size = ARENA_DEFAULT_RESERVE_SIZE,  \
                                  .commit_size = ARENA_DEFAULT_COMMIT_SIZE,    \
                                  .allocation_site_file = __FILE__,            \
                                  .allocation_site_line = __LINE__,            \
                                  __VA_ARGS__}) WarningIgnoreEnd

LIBDEF void arena_release(Arena *arena);
LIBDEF void *arena_push(Arena *arena, u64 size, u64 align, b32 zero);
LIBDEF u64 arena_pos(Arena *arena);
LIBDEF void arena_pop_to(Arena *arena, u64 pos);
LIBDEF void arena_clear(Arena *arena);
LIBDEF void arena_pop(Arena *arena, u64 amt);
LIBDEF Temp temp_begin(Arena *arena);
LIBDEF void temp_end(Temp temp);

#define push_array_no_zero_aligned(a, T, c, align)                             \
  (T *)arena_push((a), sizeof(T) * (c), (align), (0))
#define push_array_aligned(a, T, c, align)                                     \
  (T *)arena_push((a), sizeof(T) * (c), (align), (1))
#define push_array_no_zero(a, T, c)                                            \
  push_array_no_zero_aligned(a, T, c, Max(8, AlignOf(T)))
#define push_array(a, T, c) push_array_aligned(a, T, c, Max(8, AlignOf(T)))

#define s(s) (String){.ptr = (u8 *)s, .size = sizeof(s) - 1}
#define STFmt "%.*s"
#define STArg(s) (i32)(s).size, (s).ptr

// strings
typedef struct String String;
struct String {
  u8 *ptr;
  u64 size;
};

typedef struct StringNode StringNode;
struct StringNode {
  StringNode *next;
  String string;
};

typedef struct StringList StringList;
struct StringList {
  StringNode *first;
  StringNode *last;
  u64 count;
  u64 total_size;
};

typedef struct StringChunkNode StringChunkNode;
struct StringChunkNode {
  StringChunkNode *next;
  u64 count;
  u64 cap;
  u64 total_size;
  u8 *ptr;
};

typedef struct StringJoin StringJoin;
struct StringJoin {
  String pre;
  String sep;
  String post;
};

typedef u32 StringMatchFlags;
enum {
  StringMatchFlag_CaseInsensitive = (1 << 0),
};

typedef u32 StringSplitFlags;
enum {
  StringSplitFlag_KeepEmpties = (1 << 0),
};

LIBDEF String string_zero(void);
LIBDEF String string_from_slice(u64 size, u8 *c);
LIBDEF String string_from_cstring(const char *c);
LIBDEF String string_range(u8 *first, u8 *one_past_last);
LIBDEF String string_cat(Arena *arena, String s1, String s2);
LIBDEF String string_chop(String str, u64 amt);
LIBDEF String string_push_copy(Arena *arena, String s);
LIBDEF String string_prefix(String str, u64 size);
LIBDEF String string_skip(String str, u64 amt);
LIBDEF String string_postfix(String str, u64 size);

LIBDEF b32 string_match(String a, String b, StringMatchFlags flags);
LIBDEF b32 string_starts_with(String string, String expected_prefix);
LIBDEF b32 string_ends_with(String string, String expected_suffix);
LIBDEF u64 string_find_needle(String string, u64 start_pos, String needle,
                              StringMatchFlags flags);

LIBDEF StringNode *string_list_push_node_set_string(StringList *list,
                                                    StringNode *node,
                                                    String string);
LIBDEF StringNode *string_list_push(Arena *arena, StringList *list,
                                    String string);
LIBDEF StringNode *string_list_push_node(StringList *list, StringNode *node);
LIBDEF StringNode *string_list_pop_front(StringList *list);
LIBDEF String string_list_join(Arena *arena, StringList *list,
                               StringJoin *optional_params);
LIBDEF StringList string_split(Arena *arena, String string, u8 *split_chars,
                               u64 split_char_count, StringSplitFlags flags);

LIBDEF String string_pushfv(Arena *arena, FmtStr const char *fmt, va_list args)
    FmtAttr(2, 0);
LIBDEF String stringf(Arena *arena, FmtStr const char *fmt, ...) FmtAttr(2, 3);
LIBDEF StringNode *string_list_pushf(Arena *arena, StringList *list,
                                     FmtStr const char *fmt, ...) FmtAttr(3, 4);

// files
typedef struct File File;
struct File {
  u64 u64[1];
};

typedef u32 AccessFlags;
enum {
  AccessFlag_Read = (1 << 0),
  AccessFlag_Write = (1 << 1),
  AccessFlag_Execute = (1 << 2),
  AccessFlag_Append = (1 << 3),
  AccessFlag_ShareRead = (1 << 4),
  AccessFlag_ShareWrite = (1 << 5),
  AccessFlag_Inherited = (1 << 6),
};

LIBDEF File file_zero(void);
LIBDEF b32 file_match(File a, File b);
LIBDEF File file_open(AccessFlags flags, String path);
LIBDEF void file_close(File file);

#define Swap(T, a, b)                                                          \
  do {                                                                         \
    T t__ = a;                                                                 \
    a = b;                                                                     \
    b = t__;                                                                   \
  } while (0)

typedef enum WeekDay {
  WeekDay_Sun,
  WeekDay_Mon,
  WeekDay_Tue,
  WeekDay_Wed,
  WeekDay_Thu,
  WeekDay_Fri,
  WeekDay_Sat,
  WeekDay_COUNT,
} WeekDay;

typedef enum Month {
  Month_Jan,
  Month_Feb,
  Month_Mar,
  Month_Apr,
  Month_May,
  Month_Jun,
  Month_Jul,
  Month_Aug,
  Month_Sep,
  Month_Oct,
  Month_Nov,
  Month_Dec,
  Month_COUNT,
} Month;

typedef struct DateTime DateTime;
struct DateTime {
  u16 micro_sec; // [0,999]
  u16 msec;      // [0,999]
  u16 sec;       // [0,60]
  u16 min;       // [0,59]
  u16 hour;      // [0,24]
  u16 day;       // [0,30]
  union {
    WeekDay week_day;
    u32 wday;
  };
  union {
    Month month;
    u32 mon;
  };
  u32 year; // 1 = 1 CE, 0 = 1 BC
};

typedef u64 DenseTime;

typedef u32 FilePropertyFlags;
enum {
  FilePropertyFlag_IsFolder = (1 << 0),
};

typedef struct FileProperties FileProperties;
struct FileProperties {
  u64 size;
  DenseTime modified;
  DenseTime created;
  FilePropertyFlags flags;
};

typedef union Rng1U64 Rng1U64;
union Rng1U64 {
  struct {
    u64 min;
    u64 max;
  };
  u64 v[2];
};

#define r1u64(min, max) rng_1u64((min), (max))
LIBDEF Rng1U64 rng_1u64(u64 min, u64 max);
LIBDEF u64 dim_1u64(Rng1U64 r);

LIBDEF DenseTime dense_time_from_date_time(DateTime date_time);

LIBDEF String data_from_file_path(Arena *arena, String path);
LIBDEF String string_from_file_range(Arena *arena, File file, Rng1U64 range);

LIBDEF b32 char_is_upper(u8 c);
LIBDEF u8 lower_from_char(u8 c);
LIBDEF String string_from_u64(Arena *arena, u64 n, u32 radix, u8 min_digits,
                              u8 digit_group_separator);
LIBDEF u64 u64_from_string(String string, u32 radix);
LIBDEF u64 file_read(File file, Rng1U64 rng, void *out_data);
LIBDEF FileProperties properties_from_file(File file);
// processes
typedef struct Process Process;
struct Process {
  u64 u64[1];
};

typedef struct ProcessLaunchParams ProcessLaunchParams;
struct ProcessLaunchParams {
  StringList cmd_line;
  String path;
  StringList env;
  b32 inherit_env;
  b32 debug_subprocesses;
  b32 consoleless;
  File stdout_file;
  File stderr_file;
  File stdin_file;
};

// base per-thread state bundle
typedef struct TCTX TCTX;
struct TCTX {
  // scratch arenas
  Arena *arenas[2];

  // thread name
  u8 thread_name[32];
  u64 thread_name_size;

  // source location info
  char *file_name;
  u64 line_number;

  // progress
  u64 *progress_counter_ptr;
  u64 *progress_target_ptr;
};

LIBDEF TCTX *tctx_alloc(void);
LIBDEF void tctx_release(TCTX *tctx);
LIBDEF void tctx_select(TCTX *tctx);
LIBDEF TCTX *tctx_selected(void);
LIBDEF void tctx_write_srcloc(char *file_name, u64 line_number);
LIBDEF void tctx_read_srcloc(char **file_name, u64 *line_number);
LIBDEF Arena *tctx_get_scratch(Arena **conflicts, u64 count);
#define scratch_begin(conflicts, count)                                        \
  temp_begin(tctx_get_scratch((conflicts), (count)))
#define scratch_end(scratch) temp_end(scratch)

#endif // LIB_H_

#ifdef LIB_IMPLEMENTATION
#ifndef LIB_IMPLEMENTATION_DONE_
#define LIB_IMPLEMENTATION_DONE_

#if OS_WINDOWS

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

LIBDEF void *reserve_memory(u64 size) {
  return VirtualAlloc(0, size, MEM_RESERVE, PAGE_READWRITE);
}

LIBDEF b32 commit_memory(void *ptr, u64 size) {
  return VirtualAlloc(ptr, size, MEM_COMMIT, PAGE_READWRITE) != 0;
}

LIBDEF void decommit_memory(void *ptr, u64 size) {
  VirtualFree(ptr, size, MEM_DECOMMIT);
}

LIBDEF void release_memory(void *ptr, u64 size) {
  Unused(size);
  VirtualFree(ptr, 0, MEM_RELEASE);
}

LIBDEF File file_open(AccessFlags flags, String path) {
  File result = {0};
  Temp scratch = scratch_begin(0, 0);
  int path16_count =
      MultiByteToWideChar(CP_UTF8, 0, (char *)path.ptr, (int)path.size, 0, 0);
  WCHAR *path16 = push_array(scratch.arena, WCHAR, (u64)path16_count + 1);
  MultiByteToWideChar(CP_UTF8, 0, (char *)path.ptr, (int)path.size, path16,
                      path16_count);
  path16[path16_count] = 0;
  DWORD access_flags = 0;
  DWORD share_mode = 0;
  DWORD creation_disposition = OPEN_EXISTING;
  SECURITY_ATTRIBUTES security_attributes = {sizeof(security_attributes), 0, 0};
  if (flags & AccessFlag_Read) {
    access_flags |= GENERIC_READ;
  }
  if (flags & AccessFlag_Write) {
    access_flags |= GENERIC_WRITE;
  }
  if (flags & AccessFlag_Execute) {
    access_flags |= GENERIC_EXECUTE;
  }
  if (flags & AccessFlag_ShareRead) {
    share_mode |= FILE_SHARE_READ;
  }
  if (flags & AccessFlag_ShareWrite) {
    share_mode |= FILE_SHARE_WRITE | FILE_SHARE_DELETE;
  }
  if (flags & AccessFlag_Write) {
    creation_disposition = CREATE_ALWAYS;
  }
  if (flags & AccessFlag_Append) {
    creation_disposition = OPEN_ALWAYS;
    access_flags |= FILE_APPEND_DATA;
  }
  if (flags & AccessFlag_Inherited) {
    security_attributes.bInheritHandle = 1;
  }
  HANDLE file =
      CreateFileW(path16, access_flags, share_mode, &security_attributes,
                  creation_disposition, FILE_ATTRIBUTE_NORMAL, 0);
  if (file != INVALID_HANDLE_VALUE) {
    result.u64[0] = (u64)(uintptr_t)file;
  } else {
    DWORD err = GetLastError();
    (void)err;
  }
  scratch_end(scratch);
  return result;
}

LIBDEF void file_close(File file) {
  if (file_match(file, file_zero())) {
    return;
  }
  HANDLE handle = (HANDLE)(uintptr_t)file.u64[0];
  BOOL result = CloseHandle(handle);
  (void)result;
}

LIBDEF FilePropertyFlags
w32_file_property_flags_from_dwFileAttributes(DWORD dwFileAttributes) {
  FilePropertyFlags flags = 0;
  if (dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
    flags |= FilePropertyFlag_IsFolder;
  }
  return flags;
}

LIBDEF void w32_date_time_from_system_time(DateTime *out, SYSTEMTIME *in) {
  out->year = in->wYear;
  out->mon = in->wMonth - 1;
  out->wday = in->wDayOfWeek;
  out->day = in->wDay;
  out->hour = in->wHour;
  out->min = in->wMinute;
  out->sec = in->wSecond;
  out->msec = in->wMilliseconds;
}

LIBDEF void w32_dense_time_from_file_time(DenseTime *out, FILETIME *in) {
  SYSTEMTIME systime = {0};
  FileTimeToSystemTime(in, &systime);
  DateTime date_time = {0};
  w32_date_time_from_system_time(&date_time, &systime);
  *out = dense_time_from_date_time(date_time);
}

LIBDEF u64 file_read(File file, Rng1U64 rng, void *out_data) {
  if (file_match(file, file_zero())) {
    return 0;
  }

  HANDLE handle = (HANDLE)file.u64[0];
  u8 *ptr = out_data;
  u64 off = rng.min;
  while (off != rng.max) {
    u64 amt64 = rng.max - off;
    u32 amt32 = (u32)Min(MB(32), amt64);
    DWORD read_size = 0;
    OVERLAPPED overlapped = {.Offset = (u32)off,
                             .OffsetHigh = (u32)(off >> 32)};
    if (!ReadFile(handle, ptr, amt32, &read_size, &overlapped)) {
      break;
    }
    ptr += read_size;
    off += read_size;
  }

  u64 total_read_size = off - rng.min;
  return total_read_size;
}

LIBDEF FileProperties properties_from_file(File file) {
  if (file_match(file, file_zero())) {
    FileProperties r = {0};
    return r;
  }
  FileProperties props = {0};
  HANDLE handle = (HANDLE)file.u64[0];
  BY_HANDLE_FILE_INFORMATION info;
  BOOL info_good = GetFileInformationByHandle(handle, &info);
  if (info_good) {
    u32 size_lo = info.nFileSizeLow;
    u32 size_hi = info.nFileSizeHigh;
    props.size = (u64)size_lo | (((u64)size_hi) << 32);
    w32_dense_time_from_file_time(&props.modified, &info.ftLastWriteTime);
    w32_dense_time_from_file_time(&props.created, &info.ftCreationTime);
    props.flags =
        w32_file_property_flags_from_dwFileAttributes(info.dwFileAttributes);
  }
  return props;
}

LIBDEF Process process_launch(ProcessLaunchParams *params) {
  Process result = {0};
  Temp scratch = scratch_begin(0, 0);

  // form full command string: "a" "b" "c"
  String cmd = {0};
  {
    StringJoin join = {0};
    join.pre = string_from_slice(1, (u8 *)"\"");
    join.sep = string_from_slice(3, (u8 *)"\" \"");
    join.post = string_from_slice(1, (u8 *)"\"");
    cmd = string_list_join(scratch.arena, &params->cmd_line, &join);
  }

  // utf-8 -> utf-16 (null terminated)
  int cmd16_count =
      MultiByteToWideChar(CP_UTF8, 0, (char *)cmd.ptr, (int)cmd.size, 0, 0);
  WCHAR *cmd16 = push_array(scratch.arena, WCHAR, (u64)cmd16_count + 1);
  MultiByteToWideChar(CP_UTF8, 0, (char *)cmd.ptr, (int)cmd.size, cmd16,
                      cmd16_count);
  cmd16[cmd16_count] = 0;

  WCHAR *dir16 = 0;
  if (params->path.size != 0) {
    int n = MultiByteToWideChar(CP_UTF8, 0, (char *)params->path.ptr,
                                (int)params->path.size, 0, 0);
    dir16 = push_array(scratch.arena, WCHAR, (u64)n + 1);
    MultiByteToWideChar(CP_UTF8, 0, (char *)params->path.ptr,
                        (int)params->path.size, dir16, n);
    dir16[n] = 0;
  }

  // form environment block: "k=v\0k=v\0\0" (utf-16)
  WCHAR *env_inherited = 0;
  WCHAR *env16 = 0;
  b32 use_null_env_arg = 0;
  if (params->inherit_env && params->env.count == 0) {
    use_null_env_arg = 1;
  } else {
    u64 inherited_count = 0;
    if (params->inherit_env) {
      env_inherited = GetEnvironmentStringsW();
      WCHAR *p = env_inherited;
      while (*p) {
        p += wcslen(p) + 1;
      }
      inherited_count = (u64)(p - env_inherited);
    }
    u64 cap =
        params->env.total_size * 2 + params->env.count + inherited_count + 2;
    env16 = push_array(scratch.arena, WCHAR, cap);
    u64 pos = 0;
    for (StringNode *n = params->env.first; n != 0; n = n->next) {
      int c = MultiByteToWideChar(CP_UTF8, 0, (char *)n->string.ptr,
                                  (int)n->string.size, env16 + pos,
                                  (int)(cap - pos));
      pos += (u64)c;
      env16[pos++] = 0;
    }
    if (inherited_count != 0) {
      memcpy(env16 + pos, env_inherited, inherited_count * sizeof(WCHAR));
      pos += inherited_count;
    }
    env16[pos++] = 0;
    if (pos == 1) {
      env16[pos++] = 0; // empty block needs two terminators
    }
  }

  DWORD creation_flags = CREATE_UNICODE_ENVIRONMENT;
  if (params->consoleless) {
    creation_flags |= CREATE_NO_WINDOW;
  }
  if (params->debug_subprocesses) {
    creation_flags |= DEBUG_PROCESS;
  }

  BOOL inherit_handles = 0;
  STARTUPINFOW startup_info = {sizeof(startup_info)};
  if (!file_match(params->stdout_file, file_zero())) {
    startup_info.hStdOutput = (HANDLE)(uintptr_t)params->stdout_file.u64[0];
    startup_info.dwFlags |= STARTF_USESTDHANDLES;
    inherit_handles = 1;
  }
  if (!file_match(params->stderr_file, file_zero())) {
    startup_info.hStdError = (HANDLE)(uintptr_t)params->stderr_file.u64[0];
    startup_info.dwFlags |= STARTF_USESTDHANDLES;
    inherit_handles = 1;
  }
  if (!file_match(params->stdin_file, file_zero())) {
    startup_info.hStdInput = (HANDLE)(uintptr_t)params->stdin_file.u64[0];
    startup_info.dwFlags |= STARTF_USESTDHANDLES;
    inherit_handles = 1;
  }
  PROCESS_INFORMATION process_info = {0};
  if (CreateProcessW(0, cmd16, 0, 0, inherit_handles, creation_flags,
                     use_null_env_arg ? 0 : env16, dir16, &startup_info,
                     &process_info)) {
    result.u64[0] = (u64)(uintptr_t)process_info.hProcess;
    CloseHandle(process_info.hThread);
  }

  if (env_inherited) {
    FreeEnvironmentStringsW(env_inherited);
  }
  scratch_end(scratch);
  return result;
}

#elif OS_UNIX

#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

typedef struct tm tm;
typedef struct timespec timespec;

LIBDEF DateTime lnx_date_time_from_tm(tm in, u32 msec) {
  DateTime dt = {0};
  dt.sec = in.tm_sec;
  dt.min = in.tm_min;
  dt.hour = in.tm_hour;
  dt.day = in.tm_mday - 1;
  dt.mon = in.tm_mon;
  dt.year = in.tm_year + 1900;
  dt.msec = msec;
  return dt;
}

LIBDEF DenseTime lnx_dense_time_from_timespec(timespec in) {
  i64 secs = (i64)in.tv_sec;
  i64 days = secs / 86400;
  i64 rem = secs % 86400;
  if (rem < 0) {
    rem += 86400;
    days -= 1;
  }
  i64 z = days + 719468;
  i64 era = (z >= 0 ? z : z - 146096) / 146097;
  u64 doe = (u64)(z - era * 146097);
  u64 yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  i64 y = (i64)yoe + era * 400;
  u64 doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  u64 mp = (5 * doy + 2) / 153;
  u64 d = doy - (153 * mp + 2) / 5 + 1;
  u64 m = mp < 10 ? mp + 3 : mp - 9;
  y += (m <= 2);

  DateTime date_time = {0};
  date_time.year = (u32)y;
  date_time.mon = (u32)(m - 1);
  date_time.day = (u16)(d - 1);
  date_time.hour = (u16)(rem / 3600);
  date_time.min = (u16)((rem % 3600) / 60);
  date_time.sec = (u16)(rem % 60);
  date_time.msec = (u16)(in.tv_nsec / Million(1));
  return dense_time_from_date_time(date_time);
}

LIBDEF FileProperties lnx_file_properties_from_stat(struct stat *s) {
  // TODO(nikica):
  // renamed st_ctim -> st_ctimespec
  // renamed st_mtim -> st_mtimespec
  FileProperties props = {0};
  props.size = s->st_size;
  props.created = lnx_dense_time_from_timespec(s->st_ctimespec);
  props.modified = lnx_dense_time_from_timespec(s->st_mtimespec);
  if (s->st_mode & S_IFDIR) {
    props.flags |= FilePropertyFlag_IsFolder;
  }
  return props;
}

LIBDEF u64 file_read(File file, Rng1U64 rng, void *out_data) {
  if (file_match(file, file_zero())) {
    return 0;
  }
  int fd = (int)file.u64[0];
  u64 total_num_bytes_to_read = dim_1u64(rng);
  u64 total_num_bytes_read = 0;
  u64 total_num_bytes_left_to_read = total_num_bytes_to_read;
  for (; total_num_bytes_left_to_read > 0;) {
    int read_result =
        pread(fd, (u8 *)out_data + total_num_bytes_read,
              total_num_bytes_left_to_read, rng.min + total_num_bytes_read);
    if (read_result >= 0) {
      total_num_bytes_read += read_result;
      total_num_bytes_left_to_read -= read_result;
    } else if (errno != EINTR) {
      break;
    }
  }
  return total_num_bytes_read;
}

LIBDEF FileProperties properties_from_file(File file) {
  if (file_match(file, file_zero())) {
    return (FileProperties){0};
  }
  int fd = (int)file.u64[0];
  struct stat fd_stat = {0};
  int fstat_result = fstat(fd, &fd_stat);
  FileProperties props = {0};
  if (fstat_result != -1) {
    props = lnx_file_properties_from_stat(&fd_stat);
  }
  return props;
}

LIBDEF void *reserve_memory(u64 size) {
  void *result = mmap(0, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (result == MAP_FAILED) result = 0;
  return result;
}

LIBDEF b32 commit_memory(void *ptr, u64 size) {
  return mprotect(ptr, size, PROT_READ | PROT_WRITE) == 0;
}

LIBDEF void decommit_memory(void *ptr, u64 size) {
  madvise(ptr, size, MADV_DONTNEED);
  mprotect(ptr, size, PROT_NONE);
}

LIBDEF void release_memory(void *ptr, u64 size) {
  munmap(ptr, size);
}

LIBDEF File file_open(AccessFlags flags, String path) {
  i32 unix_flags = 0;
  b32 write = (flags & (AccessFlag_Write | AccessFlag_Append)) != 0;
  if (flags & AccessFlag_Read && write) {
    unix_flags = O_RDWR;
  } else if (write) {
    unix_flags = O_WRONLY;
  } else if (flags & AccessFlag_Read) {
    unix_flags = O_RDONLY;
  }
  if (flags & AccessFlag_Append) {
    unix_flags |= O_APPEND;
  }
  if (write) {
    unix_flags |= O_CREAT;
  }
  if ((flags & AccessFlag_Write) && !(flags & AccessFlag_Append)) {
    unix_flags |= O_TRUNC;
  }
  unix_flags |= O_CLOEXEC;
  i32 fd = open((char *)path.ptr, unix_flags, 0755);
  File handle = {0};
  if (fd != -1) {
    handle.u64[0] = (u64)fd;
  }
  return handle;
}

LIBDEF void file_close(File file) {
  if (file_match(file, file_zero())) {
    return;
  }
  int fd = (int)file.u64[0];
  close(fd);
}

#else
#error Operating system backend not found
#endif

LIBDEF File file_zero(void) {
  File f = {0};
  return f;
}

LIBDEF b32 file_match(File a, File b) {
  b32 result = MemoryMatchStruct(&a, &b);
  return result;
}

LIBDEF Rng1U64 rng_1u64(u64 min, u64 max) {
  Rng1U64 r = {min, max};
  if (r.min > r.max) {
    Swap(u64, r.min, r.max);
  }
  return r;
}

LIBDEF u64 dim_1u64(Rng1U64 r) {
  u64 c = ((r.max > r.min) ? (r.max - r.min) : 0);
  return c;
}

LIBDEF DenseTime dense_time_from_date_time(DateTime date_time) {
  DenseTime result = 0;
  result += date_time.year;
  result *= 12;
  result += date_time.mon;
  result *= 31;
  result += date_time.day;
  result *= 24;
  result += date_time.hour;
  result *= 60;
  result += date_time.min;
  result *= 61;
  result += date_time.sec;
  result *= 1000;
  result += date_time.msec;
  return (result);
}

LIBDEF String data_from_file_path(Arena *arena, String path) {
  File file = file_open(AccessFlag_Read | AccessFlag_ShareRead, path);
  FileProperties props = properties_from_file(file);
  String data = string_from_file_range(arena, file, r1u64(0, props.size));
  file_close(file);
  return data;
}

LIBDEF String string_from_file_range(Arena *arena, File file, Rng1U64 range) {
  u64 pre_pos = arena_pos(arena);
  String result;
  result.size = dim_1u64(range);
  result.ptr = push_array_no_zero(arena, u8, result.size);
  u64 actual_read_size = file_read(file, range, result.ptr);
  if (actual_read_size < result.size) {
    arena_pop_to(arena, pre_pos + actual_read_size);
    result.size = actual_read_size;
  }
  return result;
}

read_only global u8 integer_symbols[16] = {
    '0', '1', '2', '3', '4', '5', '6', '7',
    '8', '9', 'A', 'B', 'C', 'D', 'E', 'F',
};

// NOTE(rjf): Includes reverses for uppercase and lowercase hex.
read_only global u8 integer_symbol_reverse[128] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

LIBDEF u64 u64_from_string(String string, u32 radix) {
  u64 x = 0;
  if (1 < radix && radix <= 16) {
    for (u64 i = 0; i < string.size; i += 1) {
      x *= radix;
      x += integer_symbol_reverse[string.ptr[i] & 0x7F];
    }
  }
  return x;
}

LIBDEF b32 char_is_upper(u8 c) {
  return ('A' <= c && c <= 'Z');
}

LIBDEF u8 lower_from_char(u8 c) {
  if (char_is_upper(c)) {
    c += ('a' - 'A');
  }
  return c;
}

LIBDEF String string_from_u64(Arena *arena, u64 n, u32 radix, u8 min_digits,
                              u8 digit_group_separator) {
  String result = {0};
  {
    // rjf: prefix
    String prefix = {0};
    switch (radix) {
    case 16: {
      prefix = s("0x");
    } break;
    case 8: {
      prefix = s("0o");
    } break;
    case 2: {
      prefix = s("0b");
    } break;
    }

    // rjf: determine # of chars between separators
    u8 digit_group_size = 3;
    switch (radix) {
    default:
      break;
    case 2:
    case 8:
    case 16: {
      digit_group_size = 4;
    } break;
    }

    // rjf: prep
    u64 needed_leading_0s = 0;
    {
      u64 needed_digits = 1;
      {
        u64 u64_reduce = n;
        for (;;) {
          u64_reduce /= radix;
          if (u64_reduce == 0) {
            break;
          }
          needed_digits += 1;
        }
      }
      needed_leading_0s =
          (min_digits > needed_digits) ? min_digits - needed_digits : 0;
      u64 needed_separators = 0;
      if (digit_group_separator != 0) {
        needed_separators =
            (needed_digits + needed_leading_0s) / digit_group_size;
        if (needed_separators > 0 &&
            (needed_digits + needed_leading_0s) % digit_group_size == 0) {
          needed_separators -= 1;
        }
      }
      result.size =
          prefix.size + needed_leading_0s + needed_separators + needed_digits;
      result.ptr = push_array_no_zero(arena, u8, result.size + 1);
      result.ptr[result.size] = 0;
    }

    // rjf: fill contents
    {
      u64 u64_reduce = n;
      u64 digits_until_separator = digit_group_size;
      for (u64 idx = 0; idx < result.size; idx += 1) {
        if (digits_until_separator == 0 && digit_group_separator != 0) {
          result.ptr[result.size - idx - 1] = digit_group_separator;
          digits_until_separator = digit_group_size + 1;
        } else {
          result.ptr[result.size - idx - 1] =
              lower_from_char(integer_symbols[u64_reduce % radix]);
          u64_reduce /= radix;
        }
        digits_until_separator -= 1;
        if (u64_reduce == 0) {
          break;
        }
      }
      for (u64 leading_0_idx = 0; leading_0_idx < needed_leading_0s;
           leading_0_idx += 1) {
        result.ptr[prefix.size + leading_0_idx] = '0';
      }
    }

    // rjf: fill prefix
    if (prefix.size != 0) {
      MemoryCopy(result.ptr, prefix.ptr, prefix.size);
    }
  }
  return result;
}

LIBDEF Arena *arena_alloc_(ArenaParams *params) {
  u64 reserve_size = params->reserve_size;
  u64 commit_size = params->commit_size;

  // reserve/commit initial block
  void *base = params->optional_backing_buffer;
  if (base == 0) {
    // round up reserve/commit sizes
    reserve_size = AlignPow2(reserve_size, DEFAULT_PAGE_SIZE);
    commit_size = AlignPow2(commit_size, DEFAULT_PAGE_SIZE);

    base = reserve_memory(reserve_size);
    commit_memory(base, commit_size);
  }

  // extract arena header & fill
  Arena *arena = base;
  arena->prev = 0;
  arena->current = arena;
  arena->cmt_size = commit_size;
  arena->res_size = reserve_size;
  arena->base_pos = 0;
  arena->pos = ARENA_HEADER_SIZE;
  arena->cmt = commit_size;
  arena->res = reserve_size;
  arena->allocation_site_file = params->allocation_site_file;
  arena->allocation_site_line = params->allocation_site_line;
  arena->name = params->name;
  arena->free_last = 0;

  return arena;
}

LIBDEF void arena_release(Arena *arena) {
  for (Arena *n = arena->free_last, *prev = 0; n != 0; n = prev) {
    prev = n->prev;
    release_memory(n, n->res);
  }
  for (Arena *n = arena->current, *prev = 0; n != 0; n = prev) {
    prev = n->prev;
    release_memory(n, n->res);
  }
}

LIBDEF void *arena_push(Arena *arena, u64 size, u64 align, b32 zero) {
  Arena *current = arena->current;
  u64 pos_pre = AlignPow2(current->pos, align);
  u64 pos_pst = pos_pre + size;

  // TODO: Newly allocated arenas already have zeroed commited pages,
  //       so this unnecessarily zeroes them again.

  // compute the size we need to zero
  u64 size_to_zero = 0;
  if (zero) {
    size_to_zero = Min(current->cmt, pos_pst) - pos_pre;
  }

  // chain
  if (current->res < pos_pst) {
    Arena *new_block = 0;

    // first-fit search of previously popped blocks
    {
      Arena *prev_block = 0;
      for (new_block = arena->free_last; new_block != 0;
           prev_block = new_block, new_block = new_block->prev) {
        if (new_block->res >= AlignPow2(new_block->pos, align) + size) {
          if (prev_block) {
            prev_block->prev = new_block->prev;
          } else {
            arena->free_last = new_block->prev;
          }
          break;
        }
      }
    }

    if (new_block == 0) {
      u64 res_size = arena->res_size;
      u64 cmt_size = arena->cmt_size;
      if (size + ARENA_HEADER_SIZE > res_size) {
        res_size = AlignPow2(size + ARENA_HEADER_SIZE, align);
        cmt_size = AlignPow2(size + ARENA_HEADER_SIZE, align);
      }
      new_block =
          arena_alloc(.reserve_size = res_size, .commit_size = cmt_size,
                      .allocation_site_file = arena->allocation_site_file,
                      .allocation_site_line = arena->allocation_site_line);
      size_to_zero = 0;
    } else {
      // recycled block memory is dirty
      size_to_zero = zero ? size : 0;
    }

    new_block->base_pos = current->base_pos + current->res;
    SLLStackPush_N(arena->current, new_block, prev);

    current = new_block;
    pos_pre = AlignPow2(current->pos, align);
    pos_pst = pos_pre + size;
  }

  // commit new pages, if needed
  if (current->cmt < pos_pst) {
    u64 cmt_pst_aligned = pos_pst + current->cmt_size - 1;
    cmt_pst_aligned -= cmt_pst_aligned % current->cmt_size;
    u64 cmt_pst_clamped = ClampTop(cmt_pst_aligned, current->res);
    u64 cmt_size = cmt_pst_clamped - current->cmt;
    u8 *cmt_ptr = (u8 *)current + current->cmt;
    commit_memory(cmt_ptr, cmt_size);
    current->cmt = cmt_pst_clamped;
  }

  // push onto current block
  void *result = 0;
  if (current->cmt >= pos_pst) {
    result = (u8 *)current + pos_pre;
    current->pos = pos_pst;
    MemoryZero(result, size_to_zero);
  }

  return result;
}

LIBDEF u64 arena_pos(Arena *arena) {
  Arena *current = arena->current;
  return current->base_pos + current->pos;
}

LIBDEF void arena_pop_to(Arena *arena, u64 pos) {
  u64 big_pos = ClampBot(ARENA_HEADER_SIZE, pos);
  Arena *current = arena->current;

  for (Arena *prev = 0; current->base_pos >= big_pos; current = prev) {
    prev = current->prev;
    current->pos = ARENA_HEADER_SIZE;
    SLLStackPush_N(arena->free_last, current, prev);
  }

  arena->current = current;
  u64 new_pos = big_pos - current->base_pos;
  AssertAlways(new_pos <= current->pos, "pop only goes back, never past pos");
  current->pos = new_pos;
}

LIBDEF void arena_clear(Arena *arena) {
  arena_pop_to(arena, 0);
}

LIBDEF void arena_pop(Arena *arena, u64 amt) {
  u64 pos_old = arena_pos(arena);
  u64 pos_new = pos_old;
  if (amt < pos_old) {
    pos_new = pos_old - amt;
  }
  arena_pop_to(arena, pos_new);
}

LIBDEF Temp temp_begin(Arena *arena) {
  Temp temp = {arena, arena_pos(arena)};
  return temp;
}

LIBDEF void temp_end(Temp temp) {
  arena_pop_to(temp.arena, temp.pos);
}

LIBDEF String string_zero(void) {
  return (String){0};
}

LIBDEF String string_from_slice(u64 size, u8 *c) {
  String result = {.ptr = c, .size = size};
  return result;
}

LIBDEF String string_from_cstring(const char *c) {
  return string_from_slice(strlen(c), (u8 *)c);
}

LIBDEF String string_range(u8 *first, u8 *one_past_last) {
  String result = {first, (u64)(one_past_last - first)};
  return result;
}

LIBDEF String string_cat(Arena *arena, String s1, String s2) {
  String str;
  str.size = s1.size + s2.size;
  str.ptr = push_array_no_zero(arena, u8, str.size + 1);
  MemoryCopy(str.ptr, s1.ptr, s1.size);
  MemoryCopy(str.ptr + s1.size, s2.ptr, s2.size);
  str.ptr[str.size] = 0;
  return str;
}

LIBDEF String string_push_copy(Arena *arena, String s) {
  String str;
  str.size = s.size;
  str.ptr = push_array_no_zero(arena, u8, str.size + 1);
  MemoryCopy(str.ptr, s.ptr, s.size);
  str.ptr[str.size] = 0;
  return str;
}

LIBDEF String string_chop(String str, u64 amt) {
  amt = ClampTop(amt, str.size);
  str.size -= amt;
  return str;
}

LIBDEF String string_prefix(String str, u64 size) {
  str.size = ClampTop(size, str.size);
  return str;
}

LIBDEF String string_skip(String str, u64 amt) {
  amt = ClampTop(amt, str.size);
  str.ptr += amt;
  str.size -= amt;
  return str;
}

LIBDEF String string_postfix(String str, u64 size) {
  size = ClampTop(size, str.size);
  str.ptr = (str.ptr + str.size) - size;
  str.size = size;
  return str;
}

LIBDEF b32 string_match(String a, String b, StringMatchFlags flags) {
  Unused(flags);

  if (a.size != b.size) {
    return 0;
  }

  for (u64 i = 0; i < a.size; i += 1) {
    if (a.ptr[i] != b.ptr[i]) {
      return 0;
    }
  }

  return 1;
}

LIBDEF b32 string_starts_with(String string, String expected_prefix) {
  return string_match(string_prefix(string, expected_prefix.size),
                      expected_prefix, 0);
}

LIBDEF b32 string_ends_with(String string, String expected_suffix) {
  return string_match(string_postfix(string, expected_suffix.size),
                      expected_suffix, 0);
}

LIBDEF u64 string_find_needle(String string, u64 start_pos, String needle,
                              StringMatchFlags flags) {
  Unused(flags);
  if (needle.size > 0 && needle.size <= string.size) {
    u8 *p = string.ptr + start_pos;
    u8 *stop_p = string.ptr + string.size - needle.size;
    String needle_tail = string_skip(needle, 1);
    for (; p <= stop_p; p += 1) {
      if (*p == needle.ptr[0]) {
        if (string_match(string_range(p + 1, p + 1 + needle_tail.size),
                         needle_tail, 0)) {
          return (u64)(p - string.ptr);
        }
      }
    }
  }
  return string.size;
}

LIBDEF StringNode *string_list_push_node_set_string(StringList *list,
                                                    StringNode *node,
                                                    String string) {
  SLLQueuePush(list->first, list->last, node);
  list->count += 1;
  list->total_size += string.size;
  node->string = string;
  return node;
}

LIBDEF StringNode *string_list_push(Arena *arena, StringList *list,
                                    String string) {
  StringNode *node = push_array(arena, StringNode, 1);
  string_list_push_node_set_string(list, node, string);
  return node;
}

LIBDEF StringNode *string_list_push_node(StringList *list, StringNode *node) {
  SLLQueuePush(list->first, list->last, node);
  list->count += 1;
  list->total_size += node->string.size;
  return node;
}

LIBDEF StringNode *string_list_pop_front(StringList *list) {
  StringNode *node = 0;
  if (list->count) {
    node = list->first;
    Assert(list->total_size >= list->first->string.size,
           "total size includes node, else corrupt");
    list->count -= 1;
    list->total_size -= list->first->string.size;
    SLLQueuePop(list->first, list->last);
  }
  return node;
}

LIBDEF String string_list_join(Arena *arena, StringList *list,
                               StringJoin *optional_params) {
  StringJoin join = {0};
  if (optional_params != 0) {
    MemoryCopyStruct(&join, optional_params);
  }
  u64 sep_count = 0;
  if (list->count > 0) {
    sep_count = list->count - 1;
  }
  String result;
  result.size = join.pre.size + join.post.size + sep_count * join.sep.size +
                list->total_size;
  u8 *ptr = result.ptr = push_array(arena, u8, result.size + 1);
  MemoryCopy(ptr, join.pre.ptr, join.pre.size);
  ptr += join.pre.size;
  for (StringNode *node = list->first; node != 0; node = node->next) {
    MemoryCopy(ptr, node->string.ptr, node->string.size);
    ptr += node->string.size;
    if (node->next != 0) {
      MemoryCopy(ptr, join.sep.ptr, join.sep.size);
      ptr += join.sep.size;
    }
  }
  MemoryCopy(ptr, join.post.ptr, join.post.size);
  ptr += join.post.size;
  *ptr = 0;
  return result;
}

LIBDEF StringList string_split(Arena *arena, String string, u8 *split_chars,
                               u64 split_char_count, StringSplitFlags flags) {
  StringList list = {0};
  b32 keep_empties = (flags & StringSplitFlag_KeepEmpties);
  u8 *ptr = string.ptr;
  u8 *opl = string.ptr + string.size;
  for (; ptr < opl;) {
    u8 *first = ptr;
    for (; ptr < opl; ptr += 1) {
      u8 c = *ptr;
      b32 is_split = 0;
      for (u64 i = 0; i < split_char_count; i += 1) {
        if (split_chars[i] == c) {
          is_split = 1;
          break;
        }
      }
      if (is_split) {
        break;
      }
    }
    String part = string_range(first, ptr);
    if (keep_empties || part.size > 0) {
      string_list_push(arena, &list, part);
    }
    ptr += 1;
  }
  return list;
}

LIBDEF String string_pushfv(Arena *arena, const char *fmt, va_list args) {
  va_list args2;
  va_copy(args2, args);
  u64 needed_bytes = (u64)vsnprintf(0, 0, fmt, args) + 1;
  String result = {0};
  result.ptr = push_array(arena, u8, needed_bytes);
  result.size = (u64)vsnprintf((char *)result.ptr, needed_bytes, fmt, args2);
  result.ptr[result.size] = 0;
  va_end(args2);
  return result;
}

LIBDEF String stringf(Arena *arena, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  String result = string_pushfv(arena, fmt, args);
  va_end(args);
  return result;
}

LIBDEF StringNode *string_list_pushf(Arena *arena, StringList *list,
                                     const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  String string = string_pushfv(arena, fmt, args);
  StringNode *result = string_list_push(arena, list, string);
  va_end(args);
  return result;
}

thread_static TCTX *tctx_thread_local;

// thread-context allocation & selection
LIBDEF TCTX *tctx_alloc(void) {
  Arena *arena_0 = arena_alloc();
  Arena *arena_1 = arena_alloc();
  TCTX *tctx = push_array(arena_0, TCTX, 1);
  tctx->arenas[0] = arena_0;
  tctx->arenas[1] = arena_1;
  return tctx;
}

LIBDEF void tctx_release(TCTX *tctx) {
  arena_release(tctx->arenas[1]);
  arena_release(tctx->arenas[0]);
}

LIBDEF void tctx_select(TCTX *tctx) {
  tctx_thread_local = tctx;
}

LIBDEF TCTX *tctx_selected(void) {
  return tctx_thread_local;
}

// thread source-locations
LIBDEF void tctx_write_srcloc(char *file_name, u64 line_number) {
  TCTX *tctx = tctx_selected();
  tctx->file_name = file_name;
  tctx->line_number = line_number;
}

LIBDEF void tctx_read_srcloc(char **file_name, u64 *line_number) {
  TCTX *tctx = tctx_selected();
  *file_name = tctx->file_name;
  *line_number = tctx->line_number;
}

// scratch arenas
LIBDEF Arena *tctx_get_scratch(Arena **conflicts, u64 count) {
  TCTX *tctx = tctx_selected();
  // TODO(nikica) : initialize in begginnig;
  if (!tctx) {
    tctx = tctx_alloc();
    tctx_select(tctx);
  }
  Arena *result = 0;
  Arena **arena_ptr = tctx->arenas;
  for (u64 i = 0; i < ArrayCount(tctx->arenas); i += 1, arena_ptr += 1) {
    Arena **conflict_ptr = conflicts;
    b32 has_conflict = 0;
    for (u64 j = 0; j < count; j += 1, conflict_ptr += 1) {
      if (*arena_ptr == *conflict_ptr) {
        has_conflict = 1;
        break;
      }
    }
    if (!has_conflict) {
      result = *arena_ptr;
      break;
    }
  }
  return result;
}

#endif // LIB_IMPLEMENTATION_DONE_
#endif // LIB_IMPLEMENTATION
