#include <stdio.h>
#include <string.h>
#include <ctype.h>

// 统计字符数
void countChar(FILE *file) {
    int count = 0;
    int ch;
    
    // 重置文件指针到开头
    rewind(file);
    
    // 逐个读取字符
    while ((ch = fgetc(file)) != EOF) {
        count++;
    }
    
    printf("字符数：%d\n", count);
}

// 统计单词数
void countWord(FILE *file) {
    int count = 0;
    int ch;
    int inWord = 0;
    
    // 重置文件指针到开头
    rewind(file);
    
    // 逐个读取字符
    while ((ch = fgetc(file)) != EOF) {
        // 如果遇到空格或逗号，表示单词结束
        if (ch == ' ' || ch == ',') {
            inWord = 0;
        } else {
            // 如果当前不在单词中，说明遇到新单词
            if (inWord == 0) {
                count++;
                inWord = 1;
            }
        }
    }
    
    printf("单词数：%d\n", count);
}

int main(int argc, char *argv[]) {
    // 检查参数个数
    if (argc != 3) {
        printf("使用方法：%s -c/-w 文件名\n", argv[0]);
        return 1;
    }
    
    // 检查参数是否正确
    if (strcmp(argv[1], "-c") != 0 && strcmp(argv[1], "-w") != 0) {
        printf("错误：参数必须是 -c 或 -w\n");
        return 1;
    }
    
    // 打开文件
    FILE *file = fopen(argv[2], "r");
    if (file == NULL) {
        printf("错误：无法打开文件 %s\n", argv[2]);
        return 1;
    }
    
    // 根据参数执行对应功能
    if (strcmp(argv[1], "-c") == 0) {
        countChar(file);
    } else if (strcmp(argv[1], "-w") == 0) {
        countWord(file);
    }
    
    // 关闭文件
    fclose(file);
    
    return 0;
}
