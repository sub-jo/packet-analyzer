#include<stdio.h>
#include "packet_utils.h"


void print_packet_info(const unsigned char *data,int length){
	printf("Packet length: %d\n", length);
	for(int i=0;i<length;++i){
	  printf("%0x2",data[i]);
	}
	printf("\n");

}
