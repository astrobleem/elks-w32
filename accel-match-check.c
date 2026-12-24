/* Controlled matching unit test. Modifier values here are supplied
 * explicitly, not observations of the stock ASCII keyboard backend. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
typedef uint32_t U32;
#define W32_ACCEL_MATCH_TEST 1
#include "wide-accel.h"
int main(void)
{
    struct accel_table *t=&accel_tables[0];
    t->count=4;
    t->entries[0]=(struct accel_entry){F_VIRTKEY,'A',101};
    t->entries[1]=(struct accel_entry){0,'b',102};
    t->entries[2]=(struct accel_entry){F_VIRTKEY|F_CONTROL,'C',103};
    t->entries[3]=(struct accel_entry){F_ALT,'d',104};
    assert(accel_match(t,'A','a',0)==101);
    assert(!accel_match(t,'A','A',F_SHIFT));
    assert(!accel_match(t,'A','a',0x8000u));
    assert(accel_match(t,'B','b',0)==102);
    assert(!accel_match(t,'B','B',F_SHIFT));
    assert(!accel_match(t,'C','c',0));
    assert(accel_match(t,'C','c',F_CONTROL)==103);
    assert(!accel_match(t,'C','c',F_CONTROL|F_SHIFT));
    assert(!accel_match(t,'D','d',0));
    assert(accel_match(t,'D','d',F_ALT)==104);
    assert(!accel_match(t,'D','d',F_CONTROL|F_ALT));
    puts("Accelerator matcher accepts only exactly reported virtual-key modifiers and matching ANSI characters");
    return 0;
}
