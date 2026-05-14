*This project has been created as part of the 42 curriculum by btop.*

# ft_printf

## Açıklama
`ft_printf` projesi, standart C kütüphanesinde bulunan `printf` fonksiyonunun özel bir uygulamasıdır. Bu projenin temel amacı, C dilinde **variadic fonksiyonların** (sayısı önceden bilinmeyen parametreleri alan fonksiyonlar) nasıl kullanılacağını öğrenmek ve verilerin biçimlendirilip standart çıktıya (stdout) nasıl yazdırıldığının arka planındaki mekanizmayı anlamaktır.

Bu proje, orijinal `printf` fonksiyonunun aşağıdaki format belirleyicileri için gösterdiği davranışları başarıyla taklit eder:
- `%c` Tek bir karakter yazdırır.
- `%s` Bir karakter dizisi (string) yazdırır.
- `%p` `void *` tipindeki bellek adresini (pointer) on altılık (hexadecimal) formatta yazdırır.
- `%d` Onluk tabanda (decimal) işaretli bir sayı yazdırır.
- `%i` Onluk tabanda (base 10) bir tam sayı (integer) yazdırır.
- `%u` Onluk tabanda işaretsiz (unsigned) bir sayı yazdırır.
- `%x` On altılık tabanda (hexadecimal) küçük harflerle bir sayı yazdırır.
- `%X` On altılık tabanda (hexadecimal) büyük harflerle bir sayı yazdırır.
- `%%` Yüzde işaretinin kendisini yazdırır.

##  Proje Hakkında
`ft_printf` projesi, C standart kütüphanesindeki meşhur `printf` fonksiyonunun baştan yazılmış özel bir versiyonudur. Bu projenin temel amacı; C dilinde **variadic fonksiyonların** (sayısı önceden bilinmeyen parametreleri alan fonksiyonlar) nasıl yönetileceğini öğrenmek ve verilerin biçimlendirilip (formatlanıp) belleğe nasıl aktarıldığını arka planda donanımsal olarak kavramaktır.

Orijinal `printf` fonksiyonunda olduğu gibi, ekrana başarıyla yazdırılan toplam karakter (bayt) sayısını geri döndürür.

---

## ⚙️ Desteklenen Formatlar
Bu kütüphane, aşağıdaki format belirleyicilerini (format specifiers) eksiksiz olarak destekler:

| Belirleyici | Açıklama | Örnek Çıktı |
| :---: | :--- | :--- |
| `%c` | Tek bir karakter (char) yazdırır. | `A` |
| `%s` | Bir karakter dizisi (string) yazdırır. | `Merhaba Dünya` |
| `%p` | Bir bellek adresini (pointer) on altılık (hexadecimal) formatta yazdırır. | `0x7ffee1b2c` |
| `%d` | Onluk tabanda (decimal) işaretli bir sayı yazdırır. | `-42` |
| `%i` | Onluk tabanda (base 10) bir tam sayı (integer) yazdırır. | `42` |
| `%u` | Onluk tabanda işaretsiz (unsigned) bir sayı yazdırır. | `4294967295` |
| `%x` | On altılık tabanda (hexadecimal) küçük harflerle bir sayı yazdırır. | `ff` |
| `%X` | On altılık tabanda (hexadecimal) büyük harflerle bir sayı yazdırır. | `FF` |
| `%%` | `%` işaretinin kendisini yazdırır. | `%` |

---

## 📂 Proje Yapısı ve Dosyalar
Projemiz, kodun okunabilirliğini artırmak ve 42 Norm kurallarına (Norminette) uymak amacıyla modüler bir yapıda tasarlanmıştır:

* **`ft_printf.c`**: Ana döngüyü, metin ayrıştırma (parsing) işlemini ve format belirleyicilerine göre doğru alt fonksiyonlara yönlendirme yapan anahtarlayıcı (dispatcher) yapıyı barındırır.
* **`ft_printf_utils.c`**: Karakter yazdırma, string yazdırma ve pointer (bellek adresi) formatlama gibi temel yardımcı işlemleri içerir.
* **`ft_print_hex.c`**: Sayıları on altılık (hexadecimal) tabana çeviren özyinelemeli (recursive) matematiksel algoritmaları barındırır.
* **`ft_printf.h`**: Kullanılan tüm fonksiyon prototiplerini ve gerekli dış kütüphaneleri (`stdarg.h`, `unistd.h`) içerir.
* **`Makefile`**: Projenin derlenme aşamalarını otomatize eden talimat dosyasıdır.

---

## 🧠 Algoritma ve Veri Yapısı
**Veri Yapısı:** Projede karmaşık bir dış veri yapısına ihtiyaç duyulmamıştır. Temel mekanizma, dinamik argümanlar arasında gezinmek için `<stdarg.h>` kütüphanesinin sağladığı `va_list`, `va_start`, `va_arg` ve `va_end` makrolarına dayanmaktadır.

**Algoritma Mantığı:**
1. **Tek Geçişli (Single-pass) Ayrıştırma:** Fonksiyon, verilen string'i karakter karakter okur.
2. **Yönlendirme (Routing):** Normal karakterler doğrudan `write()` ile yazdırılır. Bir `%` karakteri görüldüğünde döngü duraklatılır ve bir sonraki karaktere bakılarak ilgili yazdıma formatı (`%d`, `%x` vb.) tespit edilir.
3. **Özyineleme (Recursion):** Matematiksel taban dönüşümleri (Örn: sayıyı 16'lık tabana çevirmek) özyinelemeli fonksiyon çağrıları ile çözülür. Sayı basamaklara ayrılıp her bir basamak anında yazdırılır.
4. **Hafıza ve Karakter Sayımı:** Ekrana yazdırılan her bir bayt, `write()` komutları üzerinden sayılarak toplanır ve nihai uzunluk (int) olarak dışarıya döndürülür. İşletim sistemi `NULL` durumlarını (Mac'te `0x0`, Linux'ta `(nil)`) işletim sistemi standartlarına uygun olarak yakalar.


## Talimatlar

### 🛠️ Kütüphaneyi Derleme (Compilation)
Proje dizininde bulunan `Makefile`, kaynak kodlarınızı (`.c` dosyaları) derleyerek diğer projelerinizde kolayca entegre edip kullanabileceğiniz statik bir kütüphane dosyası (`libftprintf.a`) oluşturur. Tüm derleme işlemleri, kod kalitesini ve güvenliğini sağlamak amacıyla 42 standartlarına uygun olarak katı derleyici bayrakları (`-Wall -Wextra -Werror`) ile gerçekleştirilir.

Derleme sürecini yönetmek için terminalinizde (proje kök dizinindeyken) aşağıdaki komutları kullanabilirsiniz:

* **`make`** (veya `make all`):
  Projedeki tüm kaynak kodları derler ve ana hedef olan `libftprintf.a` kütüphanesini kullanıma hazır hale getirir.

* **`make clean`**:
  Derleme işlemi sırasında geçici olarak oluşturulan makine kodu obje dosyalarını (`.o` uzantılı dosyalar) siler. Çalışma alanınızı gereksiz dosyalardan arındırmak için kullanışlıdır.

* **`make fclean`**:
  `clean` işleminin yaptığı temizliğe ek olarak, derlenmiş olan asıl kütüphane dosyasını (`libftprintf.a`) ve varsa derlenmiş test programlarını da siler. Projeyi ilk indirildiği tertemiz haline (fabrika ayarlarına) döndürür.

* **`make re`**:
  Önce `fclean` komutunu arka planda çalıştırarak her şeyi siler, hemen ardından `make all` komutunu tetikleyerek projeyi sıfırdan ve eksiksiz bir şekilde yeniden derler.


*This project has been created as part of the 42 curriculum by btop.*

# ft_printf

## Description
The `ft_printf` project is a custom implementation of the `printf` function found in the standard C library. The primary purpose of this project is to learn how to use **variadic functions** (functions that take an unknown number of parameters) in C and to understand the underlying mechanism of how data is formatted and printed to the standard output (stdout).

This project successfully mimics the behavior of the original `printf` function for the following format specifiers:
- `%c` Prints a single character.
- `%s` Prints a string (array of characters).
- `%p` Prints a `void *` pointer argument in hexadecimal format.
- `%d` Prints a decimal (base 10) signed number.
- `%i` Prints an integer in base 10.
- `%u` Prints an unsigned decimal (base 10) number.
- `%x` Prints a number in hexadecimal (base 16) lowercase format.
- `%X` Prints a number in hexadecimal (base 16) uppercase format.
- `%%` Prints a percent sign.

## About the Project
The `ft_printf` project is a custom-written version of the famous `printf` function from the C standard library. The main goal of this project is to learn how to manage **variadic functions** in C and to comprehend the background hardware-level mechanics of how data is formatted and transferred to memory.

Just like the original `printf` function, it returns the total number of characters (bytes) successfully printed to the screen.

---

## ⚙️ Supported Formats
This library fully supports the following format specifiers:

| Specifier | Description | Example Output |
| :---: | :--- | :--- |
| `%c` | Prints a single character. | `A` |
| `%s` | Prints a string. | `Hello World` |
| `%p` | Prints a memory address (pointer) in hexadecimal format. | `0x7ffee1b2c` |
| `%d` | Prints a signed decimal (base 10) number. | `-42` |
| `%i` | Prints an integer (base 10). | `42` |
| `%u` | Prints an unsigned decimal (base 10) number. | `4294967295` |
| `%x` | Prints a number in hexadecimal (base 16) lowercase. | `ff` |
| `%X` | Prints a number in hexadecimal (base 16) uppercase. | `FF` |
| `%%` | Prints the `%` sign itself. | `%` |

---

## 📂 Project Structure and Files
Our project is designed in a modular structure to increase code readability and comply with the 42 Norm rules (Norminette):

* **`ft_printf.c`**: Contains the main loop, text parsing operations, and the dispatcher structure that routes to the correct sub-functions based on the format specifiers.
* **`ft_printf_utils.c`**: Includes basic utility operations such as printing characters, printing strings, and formatting pointers (memory addresses).
* **`ft_print_hex.c`**: Contains the recursive mathematical algorithms that convert numbers into the hexadecimal base.
* **`ft_printf.h`**: Contains all used function prototypes and necessary external libraries (`stdarg.h`, `unistd.h`).
* **`Makefile`**: The instruction file that automates the compilation stages of the project.

---

## 🧠 Algorithm and Data Structure
**Data Structure:** No complex external data structure was needed for this project. The core mechanism relies on the `va_list`, `va_start`, `va_arg`, and `va_end` macros provided by the `<stdarg.h>` library to navigate through dynamic arguments.

**Algorithm Logic:**
1. **Single-pass Parsing:** The function reads the given string character by character.
2. **Routing:** Normal characters are printed directly using `write()`. When a `%` character is encountered, the loop pauses, checks the next character to determine the print format (e.g., `%d`, `%x`, etc.), and redirects accordingly.
3. **Recursion:** Mathematical base conversions (e.g., converting a number to base 16) are solved via recursive function calls. The number is broken down into its digits, and each digit is printed instantly.
4. **Memory and Character Counting:** Every byte printed to the screen via `write()` commands is counted and accumulated, then returned externally as the final length (int). The algorithm catches `NULL` conditions (such as `0x0` on Mac and `(nil)` on Linux) in compliance with operating system standards.

## Instructions

### 🛠️ Compiling the Library
The `Makefile` located in the project directory compiles your source codes (`.c` files) to create a static library file (`libftprintf.a`) that you can easily integrate and use in your other projects. All compilation processes are executed with strict compiler flags (`-Wall -Wextra -Werror`) in accordance with 42 standards to ensure code quality and security.

To manage the compilation process, you can use the following commands in your terminal (while in the project root directory):

* **`make`** (or `make all`):
  Compiles all source codes in the project and makes the main target, the `libftprintf.a` library, ready for use.

* **`make clean`**:
  Deletes the machine code object files (`.o` extension files) temporarily created during the compilation process. It is useful for clearing your workspace of unnecessary files.

* **`make fclean`**:
  In addition to the cleanup done by the `clean` command, it also deletes the compiled main library file (`libftprintf.a`) and any compiled test programs, if they exist. It returns the project to its completely clean, original downloaded state (factory settings).

* **`make re`**:
  First runs the `fclean` command in the background to delete everything, and immediately after triggers the `make all` command to completely recompile the project from scratch.
