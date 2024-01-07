cmake_minimum_required(VERSION 3.13)
project(babyshark VERSION 1.2 LANGUAGES CXX)

message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

# FILE(GLOB CPP_SOURCES src/*.cpp)

set(CPP_SOURCES  
src/arpdata.cpp       
src/main.cpp          
src/pkt_defs.cpp
src/arp_parser.cpp    
src/page_arp.cpp      
src/pkt_parser.cpp
src/checksum16.cpp    
src/page_base.cpp     
src/pktstats.cpp
src/common.cpp        
# src/page_gen.cpp      
src/port.cpp
src/config.cpp        
src/page_help.cpp     
src/port_list.cpp
src/data.cpp          
src/page_ifaces.cpp   
src/streamitem.cpp
src/draw_common.cpp   
# src/page_igmp.cpp     
src/streamlist.cpp
src/eth_parser.cpp    
src/page_l2.cpp       
src/table.cpp
src/igmpdata.cpp      
src/page_l3.cpp       
src/tcp_parser.cpp
src/igmp_parser.cpp   
src/page_log.cpp      
src/theme.cpp
src/ipv4_address.cpp  
# src/page_options.cpp  
src/themes.cpp
src/ipv4_parser.cpp   
# src/page_pkts.cpp     
src/tinyxml2.cpp
src/ipv6_parser.cpp   
src/page_raw.cpp      
src/udp_parser.cpp
src/loglist.cpp       
src/pages.cpp
src/mac_address.cpp   
src/page_stats.cpp)


add_executable(${CMAKE_PROJECT_NAME} ${CPP_SOURCES})
target_link_libraries(${CMAKE_PROJECT_NAME} pcap ncurses pthread)
target_compile_definitions(${CMAKE_PROJECT_NAME} PUBLIC VERSION=\"${CMAKE_PROJECT_VERSION}\")

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Wall -Werror -g -O0" )
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-Wall -Werror")

set( CMAKE_CXX_FLAGS_DEBUG "-Wall -g -O0" )
set( CMAKE_CXX_FLAGS_RELEASE "-Wall -Werror" )

set( CMAKE_EXPORT_COMPILE_COMMANDS ON)

SET(CMAKE_COLOR_DIAGNOSTICS ON)

install(TARGETS ${CMAKE_PROJECT_NAME}
    COMPONENT linapp
    DESTINATION "/usr/sbin"
    CONFIGURATIONS Release
)

SET(CPACK_GENERATOR "DEB")
SET(CPACK_DEBIAN_PACKAGE_MAINTAINER "David Verbree") #required
SET(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap-dev (>=1.10.3-1), libncurses-dev (>=6.4-4), libc6-dev (>=2.36-9)")
SET(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_CURRENT_SOURCE_DIR}/scripts/postinst;")

INCLUDE(CPack)
