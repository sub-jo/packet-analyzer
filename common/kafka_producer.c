#include <librdkafka/rdkafka.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kafka_producer.h"

int kafka_producer(const char* brokers, const char* topic, const char* message) {
    rd_kafka_t *rk;
    rd_kafka_conf_t *conf;
    char errstr[512];
    conf = rd_kafka_conf_new();
     if (rd_kafka_conf_set(conf, "bootstrap.servers", brokers, errstr, sizeof(errstr)) != RD_KAFKA_CONF_OK) {
        fprintf(stderr, "Failed to set bootstrap.servers: %s\n", errstr);
        return 1;
    }
    
    if(!(rk = rd_kafka_new(RD_KAFKA_PRODUCER, conf, errstr, sizeof(errstr)))){
 	fprintf(stderr,"%% Failed to create producer: %s\n", errstr);
	return -1;	
    }
   
   rd_kafka_topic_t *rkt = rd_kafka_topic_new(rk,topic,NULL);

   if(!rkt){
        fprintf(stderr, "%% Failed to create topic object\n");
        return -1;
   }

   if(rd_kafka_produce( rkt, RD_KAFKA_PARTITION_UA,RD_KAFKA_MSG_F_COPY,
			   (void*) message, strlen(message),
			   NULL,0,NULL)==-1){
	fprintf(stderr, "%% Failed to produce to topic %s: %s\n",topic, rd_kafka_err2str(rd_kafka_last_error()));
        return -1;
   }

   rd_kafka_poll(rk,0);
   rd_kafka_flush(rk,1000);
   rd_kafka_topic_destroy(rkt);
   rd_kafka_destroy(rk);

   return 0;

}
