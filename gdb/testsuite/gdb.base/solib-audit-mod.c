/* This testcase is part of GDB, the GNU debugger.

   Copyright 2026 Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.


*/

#define _GNU_SOURCE
#include <link.h>
#include <string.h>

/* Called when the dynamic linker searches for the test's library, while
   the program starts.  */

void __attribute__ ((noinline))
audit_saw_lib (const char *name)
{
  asm ("" ::: "memory");
}

unsigned int
la_version (unsigned int version)
{
  return LAV_CURRENT;
}

char *
la_objsearch (const char *name, uintptr_t *cookie, unsigned int flag)
{
  if (flag == LA_SER_ORIG && strstr (name, "solib-audit-lib") != NULL)
    audit_saw_lib (name);
  return (char *) name;
}
