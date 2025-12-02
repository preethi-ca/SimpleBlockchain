#define _POSIX_C_SOURCE 199309L
#include "blockchain.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

const unsigned char zero[SHA256_DIGEST_LENGTH] = {0};

void computeHash(struct block_core *blk, unsigned char *hash) {
  // SHA256( (unsigned char*)blk, sizeof(struct block_core), hash);

  EVP_MD_CTX *ctx = EVP_MD_CTX_new();
  EVP_DigestInit_ex(ctx, EVP_sha256(), NULL);

  /*
  EVP_DigestUpdate(ctx, &blk->index, sizeof(blk->index));
  EVP_DigestUpdate(ctx, &blk->timestamp.tv_sec, sizeof(blk->timestamp.tv_sec));
  EVP_DigestUpdate(ctx, &blk->timestamp.tv_nsec,
                   sizeof(blk->timestamp.tv_nsec));
  EVP_DigestUpdate(ctx, blk->data, DATA_SIZE);
  EVP_DigestUpdate(ctx, blk->p_hash, SHA256_DIGEST_LENGTH);
  EVP_DigestUpdate(ctx, &blk->nonce, sizeof(blk->nonce));
*/
  EVP_DigestUpdate(ctx, (unsigned char *)blk, sizeof(struct block_core));
  unsigned int len;
  EVP_DigestFinal_ex(ctx, hash, &len);
  //  printf("hash length %u, struct size = %lu\n", len, sizeof(struct
  //  block_core));
  EVP_MD_CTX_free(ctx);
}

int bc_init(struct blockchain *bc,
            unsigned char difficulty[SHA256_DIGEST_LENGTH]) {

  bc->count = 0;
  memcpy(bc->difficulty, difficulty, SHA256_DIGEST_LENGTH);
  return 0;
}

int bc_add_block(struct blockchain *bc, const unsigned char data[DATA_SIZE]) {

  struct block new_block;
  new_block.core.index = bc->count;
  memcpy(new_block.core.data, data, DATA_SIZE);
  clock_gettime(CLOCK_REALTIME, &new_block.core.timestamp);

  if (bc->count == 0) {
    memset(new_block.core.p_hash, 0, SHA256_DIGEST_LENGTH);
  } else {
    memcpy(new_block.core.p_hash, bc->blocks[bc->count - 1].hash,
           SHA256_DIGEST_LENGTH);
  }

  new_block.core.nonce = 0;

  while (1) {

    computeHash(&new_block.core, new_block.hash);
    if (memcmp(new_block.hash, bc->difficulty, SHA256_DIGEST_LENGTH) < 0)
      break;

    new_block.core.nonce++;

    if (new_block.core.nonce == 0) {
      return -1;
    }
  }

  bc->blocks[bc->count] = new_block;
  bc->count++;
  return 0;
}

int bc_verify(struct blockchain *bc) {

  printf("verify called\n");
  for (int i = 0; i < bc->count; i++) {

    unsigned char hash[SHA256_DIGEST_LENGTH];

    computeHash(&bc->blocks[i].core, hash);
    if (memcmp(bc->blocks[i].hash, hash, SHA256_DIGEST_LENGTH) ||
        memcmp(bc->blocks[i].hash, bc->difficulty, SHA256_DIGEST_LENGTH) >= 0)
      return -1;

    if (i == 0) {
      if (memcmp(bc->blocks[i].core.p_hash, zero, SHA256_DIGEST_LENGTH) != 0)
        return -1;
    } else {
      if (memcmp(bc->blocks[i].core.p_hash, bc->blocks[i - 1].hash,
                 SHA256_DIGEST_LENGTH) != 0)
        return -1;
    }
  }

  return 0;
}
