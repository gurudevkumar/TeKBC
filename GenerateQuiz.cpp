#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
using namespace std;
 
struct Quiz {
    char str[300];
    char a[50];
    char b[50];
    char c[50];
    char d[50];
    char right;
};
 
void addQuestion(ofstream& fp, const char* str, const char* a, const char* b,
                 const char* c, const char* d, char right) {
    Quiz q = {};
    strncpy(q.str, str, 299);
    strncpy(q.a,   a,   49);
    strncpy(q.b,   b,   49);
    strncpy(q.c,   c,   49);
    strncpy(q.d,   d,   49);
    q.right = right;
    fp.write(reinterpret_cast<char*>(&q), sizeof(q));
}
 
int main() {
    ofstream fp("Quiz.txt", ios::binary | ios::trunc);
    if (!fp) {
        cerr << "ERROR: Could not create Quiz.txt\n";
        return 1;
    }
 
    addQuestion(fp,
        "How many times will GeeksQuiz be printed in the below program?\n"
        "#include <stdio.h>\nint main()\n{\n\tint i=1024;\n"
        "\tfor (; i; i >>= 1)\n\t\tprintf(\"GeeksQuiz\");\n\treturn 0;\n}",
        "A. 10", "B. 11", "C. infinite loop", "D. compile-time error", 'B');
 
    addQuestion(fp,
        "What is the output of the below program?\n"
        "#include <stdio.h>\nint main()\n{\n\tint i=0;\n\tswitch (i)\n\t{\n"
        "\t\tcase '0': printf(\"Geeks\");\n\t\t\tbreak;\n"
        "\t\tcase '1': printf(\"Quiz\");\n\t\t\tbreak;\n"
        "\t\tdefault: printf(\"GeeksQuiz\");\n\t}\n\treturn 0;\n}",
        "A. Geeks", "B. Quiz", "C. GeeksQuiz", "D. compile-time error", 'C');
 
    addQuestion(fp,
        "Predict the output:\n#include <stdio.h>\n#define EVEN 0\n#define ODD 1\n"
        "int main()\n{\n\tint i=3;\n\tswitch (i & 1)\n\t{\n"
        "\t\tcase EVEN: printf(\"Even\");\n\t\t\tbreak;\n"
        "\t\tcase ODD:  printf(\"Odd\");\n\t\t\tbreak;\n"
        "\t\tdefault:   printf(\"Default\");\n\t}\n\treturn 0;\n}",
        "A. Even", "B. Odd", "C. Default", "D. compile-time error", 'B');
 
    addQuestion(fp,
        "Predict the output:\n#include <stdio.h>\nint main()\n{\n\tint i;\n"
        "\tif (printf(\"0\"))\n\t\ti = 3;\n\telse\n\t\ti = 5;\n"
        "\tprintf(\"%d\", i);\n\treturn 0;\n}",
        "A. 3", "B. 5", "C. 03", "D. 05", 'C');
 
    addQuestion(fp,
        "Predict the output:\n#include <stdio.h>\nint main()\n{\n"
        "\tint c = 5, no = 10;\n\tdo\n\t{\n\t\tno /= c;\n\t} while(c--);\n"
        "\tprintf(\"%d\", no);\n\treturn 0;\n}",
        "A. run-time error", "B. 1", "C. 0", "D. compile-time error", 'A');
 
    addQuestion(fp,
        "Predict the output:\n#include <stdio.h>\nint main()\n{\n"
        "\tint check=20, arr[]={10,20,30};\n\tswitch(check)\n\t{\n"
        "\t\tcase arr[0]: printf(\"Geeks \");\n"
        "\t\tcase arr[1]: printf(\"Quiz \");\n"
        "\t\tcase arr[2]: printf(\"GeeksQuiz\");\n\t}\n\treturn 0;\n}",
        "A. Quiz", "B. Quiz GeeksQuiz", "C. GeeksQuiz", "D. compile-time error", 'D');
 
    addQuestion(fp,
        "Predict the output:\n#include <stdio.h>\nint main()\n{\n"
        "\tint a=5; switch(a)\n\t{\n"
        "\t\tdefault: a=4;\n\t\tcase 6: a--;\n"
        "\t\tcase 5: a=a+1;\n\t\tcase 1: a=a-1;\n\t}\n"
        "\tprintf(\"%d\", a);\n\treturn 0;\n}",
        "A. 3", "B. 4", "C. 5", "D. none of these", 'C');
 
    addQuestion(fp,
        "Which values of x, y, z make 'a' equal to 4?\n"
        "a = (x>y) ? ((x>z)?x:z) : ((y>z)?y:z)",
        "A. x=6,y=5,z=3", "B. x=5,y=4,z=5", "C. x=6,y=3,z=5", "D. x=3,y=4,z=2", 'D');
 
    addQuestion(fp,
        "What happens when we compile and run:\n#include <stdio.h>\n"
        "int main()\n{\n\tint i=1, j;\n\tfor(;;)\n\t{\n"
        "\t\tif(i) j=--i;\n"
        "\t\tif(j<10) printf(\"GeeksQuiz\",j++);\n"
        "\t\telse break;\n\t}\n\treturn 0;\n}",
        "A. print GeeksQuiz 10 times", "B. compile-time error",
        "C. infinite loop", "D. print GeeksQuiz 9 times", 'A');
 
    addQuestion(fp,
        "Predict the output:\n#include <stdio.h>\nint main()\n{\n"
        "\tunsigned int i=65000;\n\twhile(i++!=0);\n"
        "\tprintf(\"%d\",i);\n\treturn 0;\n}",
        "A. infinite loop", "B. 0", "C. 1", "D. run-time error", 'C');
 
    addQuestion(fp,
        "Predict the output:\n#include \"stdio.h\"\nint main()\n{\n"
        "\tchar arr[100];\n\tprintf(\"%d\", scanf(\"%s\",arr));\n"
        "\t/* Input: \"Quiz\" */\n\treturn 0;\n}",
        "A. 9", "B. 1", "C. 10", "D. 100", 'B');
 
    addQuestion(fp,
        "Predict the output (base address of \"GeeksQuiz\" = 1000):\n"
        "#include <stdio.h>\nint main()\n{\n\tprintf(5+\"GeeksQuiz\");\n\treturn 0;\n}",
        "A. GeeksQuiz", "B. Quiz", "C. 1005", "D. compile-time error", 'B');
 
    addQuestion(fp,
        "Predict the output:\n#include <stdio.h>\nint main()\n{\n"
        "\tprintf(\"%c \", 5[\"GeeksQuiz\"]);\n\treturn 0;\n}",
        "A. Q", "B. s", "C. run-time error", "D. compile-time error", 'A');
 
    addQuestion(fp,
        "Predict the output:\n#include <stdio.h>\nint main(void)\n{\n"
        "\tint x = printf(\"GeeksQuiz\");\n\tprintf(\"%d\",x);\n\treturn 0;\n}",
        "A. GeeksQuiz1", "B. GeeksQuizGeeksQuiz", "C. GeeksQuiz10", "D. GeeksQuiz9", 'D');
 
    addQuestion(fp,
        "What will be the output?\n#include <stdio.h>\nint main()\n{\n"
        "\tint i;\n\tfor(i=0;i<5;i++)\n\t{\n"
        "\t\tint i=10;\n\t\tprintf(\"%d \",i);\n\t\ti++;\n\t}\n\treturn 0;\n}",
        "A. 0 1 2 3 4", "B. 10 11 12 13 14", "C. 10 10 10 10 10", "D. infinite-loop", 'C');
 
    fp.close();
    cout << "Quiz.txt created successfully with 15 questions!\n";
    cout << "Press any key to exit...";
    cin.get();
    return 0;
}