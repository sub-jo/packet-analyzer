#include <pcap.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <string.h>
#include "packet_utils.h"
#include "kafka_producer.h"

int main(){
   char *device;
   char ip[13];
   char subnet_mask[13];
   bpf_u_int32 ip_raw;
   bpf_u_int32 subnet_mask_raw;
   int lookup_return_code;
   char errbuf[PCAP_ERRBUF_SIZE];
   struct in_addr address;
 
   device = pcap_lookupdev(errbuf);
   if(device == NULL){
    fprintf(stderr,"Error: %s\n",errbuf);
    return 1;
   }
   lookup_return_code = pcap_lookupnet(
	   	   device,&ip_raw,&subnet_mask_raw,errbuf);
   if(lookup_return_code == -1){
    printf("%s\n", errbuf);
    return 1;
   }
   address.s_addr = ip_raw;
   strcpy(ip, inet_ntoa(address));
   if(ip == NULL ){
     perror("inte_ntoa");
     return 1;
   }
   address.s_addr = subnet_mask_raw;
   strcpy(subnet_mask, inet_ntoa(address));
   if(subnet_mask == NULL){
     perror("inet_ntoa");
     return 1;
   }
   printf("Device: %s\n",device);
   printf("IP address: %s\n", ip);
   printf("Subnet mask: %s\n",subnet_mask);
   int kafka_result = kafka_producer("localhost:9092","my-topic","Hello World");
   if(kafka_result == 0){ printf("Message sent successfully.\n");}
   else {        printf("Message Failed.\n");}
   return 0;
}
