#include <stdio.h>
#include <string.h>
#include "logout.h"

void Logout(){
  if(isLogin){
    IsLogin = false;
    CurrentUser.id = -1; 
    strcpy(CurrentUser.Username,"");
    strcpy(CurrentUser.Password,"");
    strcpy(CurrentUser.Role,"");

    printf("Sampai jumpa!\n");
  } else{
    printf("Logout gagal!\n");
    printf("Anda belum login, silakan login terlebih dahulu sebelum melakukan logout\n");
  }
}
