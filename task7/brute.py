from Crypto.Cipher import AES
import binascii

# 已知信息
plaintext = b'This is a top secret.'
ciphertext_hex = '764aa26b55a4da654df6b19e4bce00f4ed05e09346fb0e762583cb7da2ac93a2'
iv_hex = 'aabbccddeeff00998877665544332211'

# 将十六进制字符串转换为字节
ciphertext = binascii.unhexlify(ciphertext_hex)
iv = binascii.unhexlify(iv_hex)

def pad_key(key):
    # 确保密钥长度为16字节 (128 bits)
    if len(key) > 16:
        key = key[:16]
    elif len(key) < 16:
        key += b'#' * (16 - len(key))
    return key

def unpad_pkcs7(data):
    # 移除PKCS7填充
    padding = data[-1]
    if padding < 1 or padding > 16:
        raise ValueError("Invalid padding")
    return data[:-padding]

def try_decrypt(word, iv, ciphertext, plaintext):
    key = pad_key(word.encode())
    cipher = AES.new(key, AES.MODE_CBC, iv)
    decrypted_text = cipher.decrypt(ciphertext)
    
    # 移除解密后的填充
    try:
        unpadded_text = unpad_pkcs7(decrypted_text)
    except ValueError as e:
        # 如果解密后的文本不是有效的PKCS7填充，则跳过
        return False
    
    # 比较解密后的文本是否与原始明文相等
    if unpadded_text == plaintext:
        print(f"Found the key: {key}")
        # 移除密钥中的填充字符
        top_secret = key.rstrip(b'#')
        print(f"So the top secret is: {top_secret.decode()}")
        return True
    return False

with open('words.txt', 'r') as file:
    for line in file:
        word = line.strip()  # 移除行尾换行符
        if try_decrypt(word, iv, ciphertext, plaintext):
            break