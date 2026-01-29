#include <stdio.h>
#include <openssl/bn.h>

void printBN(char *msg, BIGNUM *a){//输出大数
	/*Use BN_bn2hex(a) for hex string
	 *Use BN_bn2dec(a) for decimal string*/
	char *number_str = BN_bn2hex(a);//BN => hex string
	printf("%s %s\n", msg, number_str);
	OPENSSL_free(number_str);
}

void printKEYS(char *msg, BIGNUM *a, BIGNUM *b){//输出完整公/私钥
	char *number_str1 = BN_bn2hex(a);
	char *number_str2 = BN_bn2hex(b);
	printf("%s: (%s,%s)\n", msg, number_str1, number_str2);
	OPENSSL_free(number_str1);
	OPENSSL_free(number_str2);
}

int main (){
	BN_CTX *ctx = BN_CTX_new();
	BIGNUM *p = BN_new();
	BIGNUM *q = BN_new();
	BIGNUM *n = BN_new();
	BIGNUM *e = BN_new();
	BIGNUM *d = BN_new();
	BIGNUM *l = BN_new();
	BIGNUM *p_one = BN_new();
	BIGNUM *q_one = BN_new();

	BN_hex2bn(&p, "F7E75FDC469067FFDC4E847C51F452DF");
	BN_hex2bn(&q, "E85CED54AF57E53E092113E62F436F4F");
	BN_hex2bn(&e, "0D88C3");
	BN_mul(n, p, q, ctx);
	printBN("n = p*q = ", n);
	BN_sub(p_one,p,BN_value_one());
	BN_sub(q_one,q,BN_value_one());
	BN_mul(l,p_one,q_one,ctx);
	BN_mod_inverse(d,e,l,ctx);
	printBN("d = ",d);
	printKEYS("PUBLIC KEY",e,n);
	printKEYS("PRIVATE KEY",d,n);
	BN_clear_free(p);
	BN_clear_free(q);
	BN_clear_free(n);
	BN_clear_free(e);
	BN_clear_free(d);
	BN_clear_free(l);
	BN_clear_free(p_one);
	BN_clear_free(q_one);
	return 0;
}