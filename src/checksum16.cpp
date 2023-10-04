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

#include "checksum16.h"


uint16_t checksum16(uint16_t oldchecksum, uint8_t *pBuffer, uint32_t len)
{
    /* Compute Internet Checksum for "count" bytes
    *         beginning at location "addr".
    */

   //Allows appending
   uint32_t sum = 0;
   uint8_t *pPtr = pBuffer;

   if(oldchecksum != 0)
   {
       sum = ~oldchecksum;
   }

    while( len > 1 )  
    {
        /*  This is the inner loop */
        
        sum += (uint32_t)PACK_U16(pPtr[0],pPtr[1]);
        pPtr += 2;
        len -= 2;
    }

    /*  Add left-over byte, if any */
    if( len > 0 )
    {
        sum += (uint32_t)PACK_U16(pPtr[0],0);
    }

    /*  Fold 32-bit sum to 16 bits */

    sum = (sum & 0xffff) + (sum >> 16);
    sum += (sum >> 16);
    

    uint16_t checksum = (uint16_t)(~sum);
    return checksum;
}