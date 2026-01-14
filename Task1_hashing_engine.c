#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/evp.h>     // Modern OpenSSL interface
#include <openssl/sha.h>
#include "blockchain.h"

#include <stdio.h>  // already there, but just in case

int main(void) {
    Block *genesis = create_genesis_block();
    if (genesis == NULL) {
        printf("Failed to create genesis block\n");
        return 1;
    }

    printf("Genesis Block:\n");
    printf("  Index: %d\n", genesis->index);
    printf("  Timestamp: %ld\n", genesis->timestamp);
    printf("  Data: %s\n", genesis->data);
    printf("  Prev Hash: %s\n", genesis->previous_hash);
    printf("  Hash: %s\n", genesis->hash);
    printf("  Nonce: %d\n", genesis->nonce);

    free(genesis);
    return 0;
}

// Helper: compute SHA-256 hash and store as 64-char hex string
static void compute_sha256_hex(const char *input, size_t len, char *output_hex) {
    unsigned char hash_bytes[SHA256_DIGEST_LENGTH];   // now compiles
    unsigned int out_len = 0;                         // we'll ignore this but must pass

    EVP_MD_CTX *mdctx = EVP_MD_CTX_new();
    if (!mdctx) {
        // handle error
        return;
    }

    if (1 != EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL)) {
        EVP_MD_CTX_free(mdctx);
        return;
    }

    if (1 != EVP_DigestUpdate(mdctx, input, len)) {
        EVP_MD_CTX_free(mdctx);
        return;
    }

    if (1 != EVP_DigestFinal_ex(mdctx, hash_bytes, &out_len)) {
        EVP_MD_CTX_free(mdctx);
        return;
    }

    EVP_MD_CTX_free(mdctx);

    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(output_hex + (i * 2), "%02x", hash_bytes[i]);
    }
    output_hex[64] = '\0';
}

void hash_block(Block *block) {
    // Build the input string exactly like real blockchains
    char input[1024];
    int len = snprintf(input, sizeof(input),
                       "%d%ld%s%s%d",
                       block->index,
                       block->timestamp,
                       block->data,
                       block->previous_hash,
                       block->nonce);

    compute_sha256_hex(input, len, block->hash);
}

Block* create_genesis_block() {
    Block *genesis = malloc(sizeof(Block));
    if (genesis == NULL) {
        return NULL;
    }

    genesis->index = 0;
    genesis->timestamp = time(NULL);
    strncpy(genesis->data, "Genesis Block", sizeof(genesis->data) - 1);
    genesis->data[sizeof(genesis->data) - 1] = '\0';
    
    // All zeros for previous hash (standard genesis convention)
    memset(genesis->previous_hash, '0', 64);
    genesis->previous_hash[64] = '\0';
    
    genesis->nonce = 0;

    // Compute the hash
    hash_block(genesis);

    return genesis;
}