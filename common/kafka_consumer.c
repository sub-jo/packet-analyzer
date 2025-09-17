#include <librdkafka/rdkafka.h>
#include <stdio.h>
#include <stdlib.h>
#include "kafka_consumer.h"

int kafka_consumer(const char* brokers, const char* topic, const char* group_id){
    rd_kafka_t *rk;
    rd_kafka_conf_t *conf;
    char errstr[512];

    conf = rd_kafka_conf_new();

    if (rd_kafka_conf_set(conf, "group.id", group_id, errstr, sizeof(errstr)) != RD_KAFKA_CONF_OK) {
        fprintf(stderr, "%% %s\n", errstr);
        return -1;
    }
    if(!(rk = rd_kafka_new(RD_KAFKA_CONSUMER,conf,errstr,sizeof(errstr))))
    {
        fprintf(stderr, "%% Failed to create consumer: %s\n", errstr);
        return -1;
    }
    if(rd_kafka_brokers_add(rk,brokers) == 0 )
    {
        fprintf(stderr, "%% No valid brokers specified\n");
        return -1;
    }
    rd_kafka_poll_set_consumer(rk);
    rd_kafka_topic_partition_list_t *topics = rd_kafka_topic_partition_list_new(1);
    rd_kafka_topic_partition_list_add(topics, topic, -1);

    if(rd_kafka_subscribe(rk,topics)){
     fprintf(stderr, "%% Failed to subscribe to %s \n",topic);
     return -1;
    }
    while(-1){
      rd_kafka_message_t *rkmessage = rd_kafka_consumer_poll(rk,1000);
      if(!rkmessage) continue;
      if(rkmessage->err){
        fprintf(stderr, "%% Consumer error: %s\n",rd_kafka_message_errstr(rkmessage));
      }
      else{
        printf("%% Received message: %.*s\n",
			(int) rkmessage->len, (const char *)rkmessage->payload);
      }
      rd_kafka_message_destroy(rkmessage);
    }
    rd_kafka_consumer_close(rk);
    rd_kafka_destroy(rk);
    return 0;
}
