import javax.crypto.Cipher;
import javax.crypto.spec.SecretKeySpec;
import java.security.MessageDigest;
import java.util.Base64;
import java.util.Scanner;

public class AES256Example {

    // Generate 256-bit AES key using SHA-256
    public static SecretKeySpec getKey(String password)
            throws Exception {

        MessageDigest sha =
                MessageDigest.getInstance("SHA-256");

        byte[] key =
                sha.digest(password.getBytes("UTF-8"));

        return new SecretKeySpec(key, "AES");
    }

    // Encryption Function
    public static String encrypt(String plainText,
                                 String password)
            throws Exception {

        SecretKeySpec secretKey =
                getKey(password);

        Cipher cipher =
                Cipher.getInstance("AES");

        cipher.init(Cipher.ENCRYPT_MODE,
                secretKey);

        byte[] encryptedBytes =
                cipher.doFinal(plainText.getBytes());

        return Base64.getEncoder()
                .encodeToString(encryptedBytes);
    }

    // Decryption Function
    public static String decrypt(String encryptedText,
                                 String password)
            throws Exception {

        SecretKeySpec secretKey =
                getKey(password);

        Cipher cipher =
                Cipher.getInstance("AES");

        cipher.init(Cipher.DECRYPT_MODE,
                secretKey);

        byte[] decryptedBytes =
                cipher.doFinal(
                        Base64.getDecoder()
                                .decode(encryptedText));

        return new String(decryptedBytes);
    }

    public static void main(String[] args)
            throws Exception {

        Scanner sc = new Scanner(System.in);

        System.out.println(
                "AES-256 Encryption/Decryption");

        System.out.println("1 -> Encryption");
        System.out.println("0 -> Decryption");

        System.out.print("\nEnter Choice: ");

        int choice = sc.nextInt();
        sc.nextLine();

        // Password input
        System.out.print("Enter Password: ");

        String password = sc.nextLine();

        // Encryption
        if (choice == 1) {

            System.out.print(
                    "Enter Plain Text: ");

            String plainText =
                    sc.nextLine();

            String encryptedText =
                    encrypt(plainText, password);

            System.out.println(
                    "\nEncrypted Text:");

            System.out.println(encryptedText);
        }

        // Decryption
        else if (choice == 0) {

            System.out.print(
                    "Enter Encrypted Text: ");

            String encryptedText =
                    sc.nextLine();

            String decryptedText =
                    decrypt(encryptedText,
                            password);

            System.out.println(
                    "\nDecrypted Text:");

            System.out.println(decryptedText);
        }

        else {

            System.out.println(
                    "Invalid Choice");
        }

        sc.close();
    }
}






/* 
Uses strong AES-256 encryption.
Very difficult to brute-force.
Supports both encryption and decryption.
Same program handles both operations.
User can enter password of any length.
Password automatically converted into 256-bit AES key.
Uses SHA-256 hashing for secure key generation.
Faster than asymmetric encryption algorithms like RSA.
Efficient for large data encryption
Platform independent because it is Java.
 */

/*
ECB mode can reveal data patterns in large files or images.
Same plaintext with same password always produces same ciphertext.
Vulnerable to dictionary attacks if weak passwords are used.
Only encrypts text input.*/