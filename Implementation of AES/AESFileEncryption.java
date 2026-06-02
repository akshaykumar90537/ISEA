import javax.crypto.Cipher;
import javax.crypto.spec.SecretKeySpec;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.security.MessageDigest;
import java.util.Scanner;

public class AESFileEncryption {

    // Generate AES-256 Key
    public static SecretKeySpec getKey(String password)
            throws Exception {

        MessageDigest sha =
                MessageDigest.getInstance("SHA-256");

        byte[] key =
                sha.digest(password.getBytes("UTF-8"));

        return new SecretKeySpec(key, "AES");
    }

    // Encrypt File
    public static void encryptFile(String inputFile,
                                   String outputFile,
                                   String password)
            throws Exception {

        SecretKeySpec key =
                getKey(password);

        Cipher cipher =
                Cipher.getInstance("AES");

        cipher.init(Cipher.ENCRYPT_MODE, key);

        FileInputStream fis =
                new FileInputStream(inputFile);

        byte[] fileBytes =
                fis.readAllBytes();

        byte[] encryptedBytes =
                cipher.doFinal(fileBytes);

        FileOutputStream fos =
                new FileOutputStream(outputFile);

        fos.write(encryptedBytes);

        fis.close();
        fos.close();

        System.out.println(
                "File Encrypted Successfully!");
    }

    // Decrypt File
    public static void decryptFile(String inputFile,
                                   String outputFile,
                                   String password) {

        try {

            SecretKeySpec key =
                    getKey(password);

            Cipher cipher =
                    Cipher.getInstance("AES");

            cipher.init(Cipher.DECRYPT_MODE, key);

            FileInputStream fis =
                    new FileInputStream(inputFile);

            byte[] encryptedBytes =
                    fis.readAllBytes();

            byte[] decryptedBytes =
                    cipher.doFinal(encryptedBytes);

            FileOutputStream fos =
                    new FileOutputStream(outputFile);

            fos.write(decryptedBytes);

            fis.close();
            fos.close();

            System.out.println(
                    "File Decrypted Successfully!");

        } catch (Exception e) {

            System.out.println(
                    "Wrong Password or Corrupted File!");
        }
    }

    public static void main(String[] args)
            throws Exception {

        Scanner sc = new Scanner(System.in);

        System.out.println("1 -> Encrypt File");
        System.out.println("0 -> Decrypt File");

        System.out.print("\nEnter Choice: ");

        int choice = sc.nextInt();
        sc.nextLine();

        System.out.print("Enter Password: ");

        String password = sc.nextLine();

        System.out.print("Enter Input File Path: ");

        String inputFile = sc.nextLine();

        System.out.print("Enter Output File Path: ");

        String outputFile = sc.nextLine();

        if (choice == 1) {

            encryptFile(inputFile,
                    outputFile,
                    password);
        }

        else if (choice == 0) {

            decryptFile(inputFile,
                    outputFile,
                    password);
        }

        else {

            System.out.println("Invalid Choice");
        }

        sc.close();
    }
}