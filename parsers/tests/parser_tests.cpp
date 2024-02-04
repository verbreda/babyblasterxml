/*
The MIT License (MIT)

Copyright (c) 2024 David Verbree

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

#include "ptp_parser.h"
#include <gtest/gtest.h>
#include "pkt_parser.h"
#include <pcap/pcap.h>
#include <string>
#include <iostream>
#include <dirent.h>


#define PTP_V1_PCAP_FILE_NAME "PTP_sync.pcap"
#define PTP_V2_PCAP_FILE_NAME "ptpv2.pcap"

#define PTP_V2_DELAY_REQ_PKT_IDX 0
#define PTP_V2_SYNC_PKT_IDX 1
#define PTP_V2_ANNOUNCE_IDX 2

char g_errBuf[PCAP_ERRBUF_SIZE];

char g_pcapPath[FILENAME_MAX];

#define BUFFER_SIZE 65535

PktParser parser;
uint8_t pktBuffer[BUFFER_SIZE];
uint32_t pktLen = 0;

pcap_t * g_pcapHandle;

static Status_t GetPCAPPacket(const char * filename, uint32_t pktIdx, uint8_t *pBuffer, uint32_t *pLen)
{
    char filepath[FILENAME_MAX];
    strcpy(filepath, g_pcapPath);
    strcat(filepath, "/");
    strcat(filepath, filename);

    g_pcapHandle = pcap_open_offline(filepath, g_errBuf);

    if(g_pcapHandle == NULL)
    {
        std::cout << "pcap_open_offline failed with" << std::string(g_errBuf) << std::endl;
        return STATUS_ERROR;
    }

    struct pcap_pkthdr *header;
    const u_char *pkt_data;

    for(uint32_t i = 0; i <= pktIdx; i++)
    {
        if(1 != pcap_next_ex(g_pcapHandle, &header, &pkt_data))
        {
            return STATUS_ERROR;
        }
    }

    if(header->len > BUFFER_SIZE)
    {
        return STATUS_ERROR;
    }

    memcpy(pBuffer, pkt_data, header->len);
    *pLen = (uint32_t)header->len;

    pcap_close(g_pcapHandle);
    return STATUS_OK;
}

TEST(TestPTPParsing, TestPTPv1SyncParsing) 
{
    parser.Clear();
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V1_PCAP_FILE_NAME, 0, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv1FollowUpParsing) 
{
    parser.Clear();
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V1_PCAP_FILE_NAME, 1, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv1DelayRequestParsing) 
{
    parser.Clear();
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V1_PCAP_FILE_NAME, 2, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv1DelayResponseParsing) 
{
    parser.Clear();
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V1_PCAP_FILE_NAME, 3, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}


TEST(TestPTPParsing, TestPTPv2DelayRequestParsing) 
{
    parser.Clear();
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V2_PCAP_FILE_NAME, PTP_V2_DELAY_REQ_PKT_IDX, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv2SyncParsing) 
{
    parser.Clear();
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V2_PCAP_FILE_NAME, PTP_V2_SYNC_PKT_IDX, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv2AnnounceParsing) 
{
    parser.Clear();
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V2_PCAP_FILE_NAME, PTP_V2_ANNOUNCE_IDX, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}


TEST(TestGenericParsing, TestGenericPCAPSForCoverage) 
{
    struct dirent *ent;
    DIR *dir = opendir (g_pcapPath);
    
    ASSERT_TRUE(dir != NULL);

    std::cout << "Reading directory: " << std::string(g_pcapPath) << std::endl;

    while ((ent = readdir(dir)) != NULL) 
    {
        if((strcmp(ent->d_name, ".") == 0)||(strcmp(ent->d_name, "..") == 0))
        {
            continue;
        }
        
        char * ext = strrchr(ent->d_name, '.');
        if (!ext) 
        {
            continue;
        } 
        else if( (strcmp(ext+1, "pcap") != 0) && 
                 (strcmp(ext+1, "cap") != 0) )
        {
            continue;
        }

        char filepath[FILENAME_MAX];
        strcpy(filepath, g_pcapPath);
        strcat(filepath, "/");
        strcat(filepath, ent->d_name);

    
        std::cout << "Processing: " << std::string(filepath) << std::endl;

        g_pcapHandle = pcap_open_offline(filepath, g_errBuf);

        ASSERT_TRUE(g_pcapHandle != NULL);
        
        struct pcap_pkthdr *header;
        const u_char *pkt_data;

        while(1 == pcap_next_ex(g_pcapHandle, &header, &pkt_data))
        {
            if(header->len <= BUFFER_SIZE)
            {
                memcpy(pktBuffer, pkt_data, header->len);
                parser.Parse(pktBuffer, (uint32_t)header->len);
            }
        }

        pcap_close(g_pcapHandle);

    }
    closedir (dir);
}

int main(int argc, char **argv)
{
    if(argc != 2)
    {
        std::cout << "Syntax: babyshark_tests <pcap_folder>" << std::endl;
        std::cout << "No pcap_folder specified -- searching default paths..." << std::endl;


        const char * searchPaths[] = 
        {
            "./pcaps"
        };

        struct stat sb;

        bool foundPath = false;
        for(int i = 0; i < 3; i++)
        {
            if (stat(searchPaths[i], &sb) == 0 && (sb.st_mode & S_IFDIR))
            {
                strcpy(g_pcapPath, searchPaths[i]);
                foundPath = true;
                break;
            }
        }

        if(foundPath)
        {
            std::cout << "Using default path " << std::string(g_pcapPath) << std::endl;
        }
        else
        {
            std::cout << "tests folder not found in default paths"<< std::endl;
            return -1;
        }
    }
    else
    {
        strcpy(g_pcapPath, argv[1]);
    }

    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
