add_executable(capture_service main.c)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PCAP REQUIRED libpcap)
pkg_check_modules(RDKAFKA REQUIRED rdkafka)

target_link_libraries(capture_service PRIVATE ${PCAP_LIBRARIES} ${RDKAFKA_LIBRARIES} common)
target_include_directories(capture_service PRIVATE ${PCAP_INCLUDE_DIRS} ${RDKAFKA_INCLUDE_DIRS})


