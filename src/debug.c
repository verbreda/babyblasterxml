/*
The MIT License (MIT)

Copyright (c) 2019 David Verbree

Permission is hereby granted, free of charge, to any person obtaining a copy of 
this software and associated documentation files (the "Software"), to deal in 
the Software without restriction, including without limitation the rights to 
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so, 
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all 
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR 
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, 
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE 
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER 
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, 
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE 
SOFTWARE.
*/

/**
 * @file debug.c
 * @brief Routines and constants for debug purposes
 * 
 */


#include "debug.h"
#include <stdio.h>


/**
 *  @brief Print a nicely formatted hex+ASCII dump of memory
 *
 *  @param [in] addr Pointer to buffer to dump
 *  @param [in] len Number of bytes to dump
 */
void DebugPrintMem(const void * const addr, uint32_t len)
{
	uint32_t i;
	unsigned char buff[17];
	unsigned char *pc = (unsigned char*)addr;

	buff[0] = 0;

	// For each data byte
	for (i = 0; i < len; i++) {
		// New line for each multiple of 16
		if ((i % 16) == 0) {
			// Do not print ASCII for the zeroth line.
			if (i != 0)
				printf (ANSI_COLOR_YELLOW "  %s" ANSI_COLOR_RESET "\r\n", buff);

			// Output the address.
			printf (ANSI_COLOR_RED "  %08lx " ANSI_COLOR_RESET, (unsigned long)addr+i);
		}

		// Print hex code for character.
		printf (ANSI_COLOR_GREEN " %02x" ANSI_COLOR_RESET, pc[i]);

		// Store a printable ASCII character for later output
		if ((pc[i] < 0x20) || (pc[i] > 0x7e))
		{
			buff[i % 16] = '.';
		}
		else
		{
			buff[i % 16] = pc[i];
		}
		//Null terminate ASCII string
		buff[(i % 16) + 1] = '\0';
	}

	// Pad out last line if not exactly 16 characters.
	while ((i % 16) != 0)
	{
		printf ("   ");
		i++;
	}

	// Print the final ASCII bit.
	printf (ANSI_COLOR_YELLOW "  %s" ANSI_COLOR_RESET "\r\n", buff);

	//Reset the color to normal
	printf(ANSI_COLOR_RESET "\r\n");

}
