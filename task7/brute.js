const crypto = require('crypto');
const fs = require('fs');
const readline = require('readline');

// Known values
const plaintext = Buffer.from('This is a top secret.');
const ciphertextHex =
  '764aa26b55a4da654df6b19e4bce00f4ed05e09346fb0e762583cb7da2ac93a2';
const ivHex = 'aabbccddeeff00998877665544332211';

const ciphertext = Buffer.from(ciphertextHex, 'hex');
const iv = Buffer.from(ivHex, 'hex');

function padKey(keyBuf) {
  if (keyBuf.length > 16) {
    return keyBuf.subarray(0, 16);
  }
  if (keyBuf.length < 16) {
    const padLen = 16 - keyBuf.length;
    return Buffer.concat([keyBuf, Buffer.alloc(padLen, '#')]);
  }
  return keyBuf;
}

function unpadPkcs7(data) {
  if (data.length === 0) {
    throw new Error('Invalid padding');
  }
  const padding = data[data.length - 1];
  if (padding < 1 || padding > 16) {
    throw new Error('Invalid padding');
  }
  for (let i = data.length - padding; i < data.length; i += 1) {
    if (data[i] !== padding) {
      throw new Error('Invalid padding');
    }
  }
  return data.subarray(0, data.length - padding);
}

function tryDecrypt(word) {
  const key = padKey(Buffer.from(word, 'utf8'));
  const decipher = crypto.createDecipheriv('aes-128-cbc', key, iv);
  decipher.setAutoPadding(false);

  let decrypted;
  try {
    decrypted = Buffer.concat([decipher.update(ciphertext), decipher.final()]);
  } catch (err) {
    return false;
  }

  let unpadded;
  try {
    unpadded = unpadPkcs7(decrypted);
  } catch (err) {
    return false;
  }

  if (unpadded.equals(plaintext)) {
    console.log(`Found the key: ${key.toString()}`);
    const topSecret = key.toString('utf8').replace(/#+$/u, '');
    console.log(`So the top secret is: ${topSecret}`);
    return true;
  }
  return false;
}

const wordsPath = process.argv[2] || 'words.txt';

const rl = readline.createInterface({
  input: fs.createReadStream(wordsPath, { encoding: 'utf8' }),
  crlfDelay: Infinity,
});

rl.on('line', (line) => {
  const word = line.trim();
  if (word.length === 0) return;
  if (tryDecrypt(word)) {
    rl.close();
  }
});

rl.on('close', () => {
  // Stream closed; nothing else to do.
});
