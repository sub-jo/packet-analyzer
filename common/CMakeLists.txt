add_library(common STATIC packet_utils.c kafka_producer.c kafka_consumer.c)

#find_package(PkgConfig REQUIRED)
#pkg_check_moduels(RDKAFKA REQUIRED IMPORTED_TARGET librdkafka)

#add_executable(producer producer.c)
#add_executable(consumer consumer.c)

#target_link_libraries(producer PkgConfig::RDKAFKA)
#target_link_libraries(consumer PkgConfig::RDKAFKA)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(common PUBLIC rdkafka)
