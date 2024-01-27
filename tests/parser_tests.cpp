#include "ptp_parser.h"
#include <gtest/gtest.h>
#include "pkt_parser.h"
#include <pcap/pcap.h>



#define PTP_V1_PCAP_FILE_NAME "PTP_sync.pcap"
#define PTP_V2_PCAP_FILE_NAME "ptpv2.pcap"

#define PTP_V2_DELAY_REQ_PKT_IDX 0
#define PTP_V2_SYNC_PKT_IDX 1
#define PTP_V2_ANNOUNCE_IDX 2

char g_errBuf[PCAP_ERRBUF_SIZE];

char g_pcapPath[FILENAME_MAX];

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

    memcpy(pBuffer, pkt_data, header->len);
    *pLen = (uint32_t)header->len;

    pcap_close(g_pcapHandle);
    return STATUS_OK;
}

TEST(TestPTPParsing, TestPTPv1SyncParsing) 
{
    PktParser parser;
    uint8_t pktBuffer[ETH_MAX_PKT_LEN_B];
    uint32_t pktLen = 0;
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V1_PCAP_FILE_NAME, 0, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv1FollowUpParsing) 
{
    PktParser parser;
    uint8_t pktBuffer[ETH_MAX_PKT_LEN_B];
    uint32_t pktLen = 0;
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V1_PCAP_FILE_NAME, 1, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv1DelayRequestParsing) 
{
    PktParser parser;
    uint8_t pktBuffer[ETH_MAX_PKT_LEN_B];
    uint32_t pktLen = 0;
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V1_PCAP_FILE_NAME, 2, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv1DelayResponseParsing) 
{
    PktParser parser;
    uint8_t pktBuffer[ETH_MAX_PKT_LEN_B];
    uint32_t pktLen = 0;
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V1_PCAP_FILE_NAME, 3, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}


TEST(TestPTPParsing, TestPTPv2DelayRequestParsing) 
{
    PktParser parser;
    uint8_t pktBuffer[ETH_MAX_PKT_LEN_B];
    uint32_t pktLen = 0;
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V2_PCAP_FILE_NAME, PTP_V2_DELAY_REQ_PKT_IDX, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv2SyncParsing) 
{
    PktParser parser;
    uint8_t pktBuffer[ETH_MAX_PKT_LEN_B];
    uint32_t pktLen = 0;
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V2_PCAP_FILE_NAME, PTP_V2_SYNC_PKT_IDX, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

TEST(TestPTPParsing, TestPTPv2AnnounceParsing) 
{
    PktParser parser;
    uint8_t pktBuffer[ETH_MAX_PKT_LEN_B];
    uint32_t pktLen = 0;
    ASSERT_TRUE(STATUS_OK == GetPCAPPacket(PTP_V2_PCAP_FILE_NAME, PTP_V2_ANNOUNCE_IDX, pktBuffer, &pktLen));
    ASSERT_TRUE(parser.Parse(pktBuffer, pktLen) == STATUS_OK);
}

int main(int argc, char **argv)
{
    if(argc != 2)
    {
        std::cout << "Syntax: babyshark_tests <pcap_folder>" << std::endl;
        std::cout << "No pcap_folder specified -- searching default paths..." << std::endl;


        const char * searchPaths[] = 
        {
            "./tests",
            "../tests",
            "../../tests"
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
