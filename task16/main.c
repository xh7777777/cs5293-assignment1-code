#include <stdio.h>
#include <openssl/bn.h>

void printBN(char *msg, BIGNUM *a){//输出大数
	/*Use BN_bn2hex(a) for hex string
	 *Use BN_bn2dec(a) for decimal string*/
	char *number_str = BN_bn2hex(a);
	printf("%s(Hex)=%s\n", msg, number_str);
	OPENSSL_free(number_str);
}


int main (){
	BN_CTX *ctx = BN_CTX_new();
	BIGNUM *n = BN_new();
	BIGNUM *e = BN_new();
	BIGNUM *m = BN_new();
	BIGNUM *signature = BN_new();
	BIGNUM *verification = BN_new();

	BN_hex2bn(&n, "AE1CD4DC432798D933779FBD46C6E1247F0CF1233595113AA51B450F18116115");
	BN_hex2bn(&e, "010001");
	BN_hex2bn(&m, "4c61756e63682061206d697373696c652e");
	BN_hex2bn(&signature, "643D6F34902D9C7EC90CB0B2BCA36C47FA37165C0005CAB026C0542CBDB6803F");

	BN_mod_exp(verification,signature,e,n,ctx);
	printBN("verification",verification);

	if(!BN_cmp(m,verification)){
		printf("Successful Verification!\n");
	}else{
		printf("Verification Failed.\n");
	}

	BN_clear_free(n);
	BN_clear_free(e);
	BN_clear_free(m);
	BN_clear_free(signature);
	BN_clear_free(verification);
	return 0;
}