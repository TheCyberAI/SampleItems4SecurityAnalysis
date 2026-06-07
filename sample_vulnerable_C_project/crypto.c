#include <stdio.h>
#include <string.h>
#include <openssl/md5.h>

void hash_password(char* pwd)
{
    unsigned char hash[MD5_DIGEST_LENGTH];

    MD5((unsigned char*)pwd, strlen(pwd), hash);

#ifdef DEBUG
    printf("hash: ");
    for (int i = 0; i < MD5_DIGEST_LENGTH; i++)
    {
        printf("%02x", hash[i]);
    }
    printf("\n");
#endif
}
