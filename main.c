#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

#define MAX_LINE_LEN 512
#define MAX_LABELS 1000
#define MAX_INSTRUCTIONS 2000

typedef struct {
    char name[64];
    uint32_t address;
} Label;

Label labels[MAX_LABELS];
int label_count = 0;

typedef struct {
    char opcode[16];
    char args[3][64];
    int arg_count;
    uint32_t address;
} Instruction;

Instruction text_instructions[MAX_INSTRUCTIONS];
int instruction_count = 0;

typedef union {
    uint32_t value;

    // R-type layout
    struct {
        uint32_t funct : 6;
        uint32_t shamt : 5;
        uint32_t rd : 5;
        uint32_t rt : 5;
        uint32_t rs : 5;
        uint32_t opcode : 6;
    } r_type;

    // I-type layout
    struct {
        uint32_t imm : 16;
        uint32_t rt : 5;
        uint32_t rs : 5;
        uint32_t opcode : 6;
    } i_type;

    // J-type layout
    struct {
        uint32_t target : 26;
        uint32_t opcode : 6;
    } j_type;
} MIPS_Inst;

uint32_t parse_register(const char* reg) {
    if (reg[0] == '$') {
        if (strcmp(reg, "$zero") == 0) return 0;
        if (strcmp(reg, "$at") == 0)   return 1;
        if (strcmp(reg, "$v0") == 0)   return 2;
        if (strcmp(reg, "$v1") == 0)   return 3;
        if (strcmp(reg, "$a0") == 0)   return 4;
        if (strcmp(reg, "$a1") == 0)   return 5;
        if (strcmp(reg, "$a2") == 0)   return 6;
        if (strcmp(reg, "$a3") == 0)   return 7;
        if (strcmp(reg, "$t0") == 0)   return 8;
        if (strcmp(reg, "$t1") == 0)   return 9;
        if (strcmp(reg, "$t2") == 0)   return 10;
        if (strcmp(reg, "$t3") == 0)   return 11;
        if (strcmp(reg, "$t4") == 0)   return 12;
        if (strcmp(reg, "$t5") == 0)   return 13;
        if (strcmp(reg, "$t6") == 0)   return 14;
        if (strcmp(reg, "$t7") == 0)   return 15;
        if (strcmp(reg, "$s0") == 0)   return 16;
        if (strcmp(reg, "$s1") == 0)   return 17;
        if (strcmp(reg, "$s2") == 0)   return 18;
        if (strcmp(reg, "$s3") == 0)   return 19;
        if (strcmp(reg, "$s4") == 0)   return 20;
        if (strcmp(reg, "$s5") == 0)   return 21;
        if (strcmp(reg, "$s6") == 0)   return 22;
        if (strcmp(reg, "$s7") == 0)   return 23;
        if (strcmp(reg, "$t8") == 0)   return 24;
        if (strcmp(reg, "$t9") == 0)   return 25;
        if (strcmp(reg, "$k0") == 0)   return 26;
        if (strcmp(reg, "$k1") == 0)   return 27;
        if (strcmp(reg, "$gp") == 0)   return 28;
        if (strcmp(reg, "$sp") == 0)   return 29;
        if (strcmp(reg, "$fp") == 0)   return 30;
        if (strcmp(reg, "$ra") == 0)   return 31;
        return (uint32_t)atoi(reg + 1);
    }
    return 0;
}

void trim(char* str) {
    char* p = str;
    int l = strlen(p);
    while (l > 0 && isspace((unsigned char)p[l - 1])) p[--l] = 0;
    while (*p && isspace((unsigned char)*p)) { p++; l--; }
    memmove(str, p, l + 1);
}

void remove_comments(char* line) {
    char* comment = strchr(line, '#');
    if (comment) *comment = '\0';
}

uint32_t get_label_address(const char* name) {
    for (int i = 0; i < label_count; i++) {
        if (strcmp(labels[i].name, name) == 0) {
            return labels[i].address;
        }
    }
    return 0;
}

void add_label(const char* name, uint32_t address) {
    strcpy(labels[label_count].name, name);
    labels[label_count].address = address;
    label_count++;
}

void parse_operands(char* operand_str, char args[3][64], int* arg_count) {
    *arg_count = 0;
    char* token = strtok(operand_str, ",");
    while (token != NULL && *arg_count < 3) {
        trim(token);
        strcpy(args[*arg_count], token);
        (*arg_count)++;
        token = strtok(NULL, ",");
    }
}

uint32_t encode_instruction(const char* opcode, char args[3][64], uint32_t current_addr) {
    MIPS_Inst inst;
    inst.value = 0;

    if (strcmp(opcode, "add") == 0) {
        inst.r_type.opcode = 0;
        inst.r_type.rs = parse_register(args[1]);
        inst.r_type.rt = parse_register(args[2]);
        inst.r_type.rd = parse_register(args[0]);
        inst.r_type.shamt = 0;
        inst.r_type.funct = 0x20;
    }
    else if (strcmp(opcode, "sub") == 0) {
        inst.r_type.opcode = 0;
        inst.r_type.rs = parse_register(args[1]);
        inst.r_type.rt = parse_register(args[2]);
        inst.r_type.rd = parse_register(args[0]);
        inst.r_type.shamt = 0;
        inst.r_type.funct = 0x22;
    }
    else if (strcmp(opcode, "and") == 0) {
        inst.r_type.opcode = 0;
        inst.r_type.rs = parse_register(args[1]);
        inst.r_type.rt = parse_register(args[2]);
        inst.r_type.rd = parse_register(args[0]);
        inst.r_type.shamt = 0;
        inst.r_type.funct = 0x24;
    }
    else if (strcmp(opcode, "or") == 0) {
        inst.r_type.opcode = 0;
        inst.r_type.rs = parse_register(args[1]);
        inst.r_type.rt = parse_register(args[2]);
        inst.r_type.rd = parse_register(args[0]);
        inst.r_type.shamt = 0;
        inst.r_type.funct = 0x25;
    }
    else if (strcmp(opcode, "slt") == 0) {
        inst.r_type.opcode = 0;
        inst.r_type.rs = parse_register(args[1]);
        inst.r_type.rt = parse_register(args[2]);
        inst.r_type.rd = parse_register(args[0]);
        inst.r_type.shamt = 0;
        inst.r_type.funct = 0x2a;
    }
    else if (strcmp(opcode, "syscall") == 0) {
        inst.value = 0x0000000c;
    }
    else if (strcmp(opcode, "addiu") == 0) {
        inst.i_type.opcode = 0x09;
        inst.i_type.rs = parse_register(args[1]);
        inst.i_type.rt = parse_register(args[0]);
        inst.i_type.imm = (uint16_t)strtol(args[2], NULL, 0);
    }
    else if (strcmp(opcode, "andi") == 0) {
        inst.i_type.opcode = 0x0c;
        inst.i_type.rs = parse_register(args[1]);
        inst.i_type.rt = parse_register(args[0]);
        inst.i_type.imm = (uint16_t)strtoul(args[2], NULL, 0);
    }
    else if (strcmp(opcode, "ori") == 0) {
        inst.i_type.opcode = 0x0d;
        inst.i_type.rs = parse_register(args[1]);
        inst.i_type.rt = parse_register(args[0]);
        inst.i_type.imm = (uint16_t)strtoul(args[2], NULL, 0);
    }
    else if (strcmp(opcode, "lui") == 0) {
        inst.i_type.opcode = 0x0f;
        inst.i_type.rs = 0;
        inst.i_type.rt = parse_register(args[0]);
        inst.i_type.imm = (uint16_t)strtoul(args[1], NULL, 0);
    }
    else if (strcmp(opcode, "lw") == 0) {
        char* open_p = strchr(args[1], '(');
        char* close_p = strchr(args[1], ')');

        int16_t offset = (int16_t)strtol(args[1], NULL, 0);

        *close_p = '\0';
        char* reg_str = open_p + 1;

        inst.i_type.opcode = 0x23;
        inst.i_type.rs = parse_register(reg_str);
        inst.i_type.rt = parse_register(args[0]);
        inst.i_type.imm = (uint16_t)offset;
    }
    else if (strcmp(opcode, "sw") == 0) {
        char* open_p = strchr(args[1], '(');
        char* close_p = strchr(args[1], ')');

        int16_t offset = (int16_t)strtol(args[1], NULL, 0);

        *close_p = '\0';
        char* reg_str = open_p + 1;

        inst.i_type.opcode = 0x2b;
        inst.i_type.rs = parse_register(reg_str);
        inst.i_type.rt = parse_register(args[0]);
        inst.i_type.imm = (uint16_t)offset;
    }
    else if (strcmp(opcode, "beq") == 0) {
        uint32_t target_addr = get_label_address(args[2]);
        int32_t offset = ((int32_t)target_addr - ((int32_t)current_addr + 4)) / 4;

        inst.i_type.opcode = 0x04;
        inst.i_type.rs = parse_register(args[0]);
        inst.i_type.rt = parse_register(args[1]);
        inst.i_type.imm = (uint16_t)offset;
    }
    else if (strcmp(opcode, "bne") == 0) {
        uint32_t target_addr = get_label_address(args[2]);
        int32_t offset = ((int32_t)target_addr - ((int32_t)current_addr + 4)) / 4;

        inst.i_type.opcode = 0x05;
        inst.i_type.rs = parse_register(args[0]);
        inst.i_type.rt = parse_register(args[1]);
        inst.i_type.imm = (uint16_t)offset;
    }
    else if (strcmp(opcode, "j") == 0) {
        uint32_t target_addr = get_label_address(args[0]);
        uint32_t instr_index = (target_addr % 268435456) / 4;

        inst.j_type.opcode = 0x02;
        inst.j_type.target = instr_index;
    }

    return inst.value;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename.asm>\n", argv[0]);
        return 1;
    }

    FILE* inFile = fopen(argv[1], "r");
    if (!inFile) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char textPath[512], dataPath[512];
    strcpy(textPath, argv[1]);
    char* dot = strrchr(textPath, '.');
    if (dot) *dot = '\0';
    strcpy(dataPath, textPath);
    strcat(textPath, ".text");
    strcat(dataPath, ".data");

    uint8_t data_bytes[10000];
    int data_byte_count = 0;

    int current_section = 0;
    uint32_t current_data_addr = 0x10010000;
    uint32_t current_text_addr = 0x00400000;

    char line_buf[MAX_LINE_LEN];

    while (fgets(line_buf, sizeof(line_buf), inFile)) {
        char raw_line[MAX_LINE_LEN];
        strcpy(raw_line, line_buf);

        remove_comments(line_buf);
        trim(line_buf);
        if (strlen(line_buf) == 0) continue;

        if (strcmp(line_buf, ".data") == 0) {
            current_section = 1;
            continue;
        }
        else if (strcmp(line_buf, ".text") == 0) {
            current_section = 2;
            continue;
        }

        if (current_section == 1) { // .data Section
            char* colon = strchr(line_buf, ':');
            if (colon) {
                *colon = '\0';
                trim(line_buf);
                add_label(line_buf, current_data_addr);
                memmove(line_buf, colon + 1, strlen(colon + 1) + 1);
                trim(line_buf);
            }
            if (strlen(line_buf) == 0) continue;

            if (strncmp(line_buf, ".asciiz", 7) == 0) {
                char* first_quote = strchr(raw_line, '"');
                char* last_quote = strrchr(raw_line, '"');
                if (first_quote && last_quote && last_quote > first_quote) {
                    for (char* p = first_quote + 1; p < last_quote; p++) {
                        if (*p == '\\' && *(p + 1) == 'n') {
                            data_bytes[data_byte_count++] = '\n';
                            p++;
                        }
                        else {
                            data_bytes[data_byte_count++] = (uint8_t)*p;
                        }
                        current_data_addr++;
                    }
                    data_bytes[data_byte_count++] = 0; // Null terminator
                    current_data_addr++;
                }
            }
        }
        else if (current_section == 2) { // .text Section
            char* colon = strchr(line_buf, ':');
            if (colon) {
                *colon = '\0';
                trim(line_buf);
                add_label(line_buf, current_text_addr);
                memmove(line_buf, colon + 1, strlen(colon + 1) + 1);
                trim(line_buf);
            }
            if (strlen(line_buf) == 0) continue;

            char opcode[16], operand_str[128] = "";

            char* space = strchr(line_buf, ' ');
            if (!space) space = strchr(line_buf, '\t');

            if (space) {
                *space = '\0';
                strcpy(opcode, line_buf);
                strcpy(operand_str, space + 1);
            }
            else {
                strcpy(opcode, line_buf);
            }

            char args[3][64];
            int arg_count = 0;
            if (strlen(operand_str) > 0) {
                parse_operands(operand_str, args, &arg_count);
            }

            if (strcmp(opcode, "li") == 0) {
                uint32_t imm = (uint32_t)strtoul(args[1], NULL, 0);
                uint16_t x_top = (imm / 65536) % 65536;
                uint16_t x_bottom = imm % 65536;

                strcpy(text_instructions[instruction_count].opcode, "lui");
                strcpy(text_instructions[instruction_count].args[0], "$at");
                sprintf(text_instructions[instruction_count].args[1], "%u", x_top);
                text_instructions[instruction_count].address = current_text_addr;
                instruction_count++;
                current_text_addr += 4;

                strcpy(text_instructions[instruction_count].opcode, "ori");
                strcpy(text_instructions[instruction_count].args[0], args[0]);
                strcpy(text_instructions[instruction_count].args[1], "$at");
                sprintf(text_instructions[instruction_count].args[2], "%u", x_bottom);
                text_instructions[instruction_count].address = current_text_addr;
                instruction_count++;
                current_text_addr += 4;
            }
            else if (strcmp(opcode, "la") == 0) {
                strcpy(text_instructions[instruction_count].opcode, "la_lui");
                strcpy(text_instructions[instruction_count].args[0], "$at");
                strcpy(text_instructions[instruction_count].args[1], args[1]);
                text_instructions[instruction_count].address = current_text_addr;
                instruction_count++;
                current_text_addr += 4;

                strcpy(text_instructions[instruction_count].opcode, "la_ori");
                strcpy(text_instructions[instruction_count].args[0], args[0]);
                strcpy(text_instructions[instruction_count].args[1], "$at");
                strcpy(text_instructions[instruction_count].args[2], args[1]);
                text_instructions[instruction_count].address = current_text_addr;
                instruction_count++;
                current_text_addr += 4;
            }
            else if (strcmp(opcode, "move") == 0) {
                strcpy(text_instructions[instruction_count].opcode, "add");
                strcpy(text_instructions[instruction_count].args[0], args[0]);
                strcpy(text_instructions[instruction_count].args[1], "$zero");
                strcpy(text_instructions[instruction_count].args[2], args[1]);
                text_instructions[instruction_count].address = current_text_addr;
                instruction_count++;
                current_text_addr += 4;
            }
            else if (strcmp(opcode, "blt") == 0) {
                strcpy(text_instructions[instruction_count].opcode, "slt");
                strcpy(text_instructions[instruction_count].args[0], "$at");
                strcpy(text_instructions[instruction_count].args[1], args[0]);
                strcpy(text_instructions[instruction_count].args[2], args[1]);
                text_instructions[instruction_count].address = current_text_addr;
                instruction_count++;
                current_text_addr += 4;

                strcpy(text_instructions[instruction_count].opcode, "bne");
                strcpy(text_instructions[instruction_count].args[0], "$at");
                strcpy(text_instructions[instruction_count].args[1], "$zero");
                strcpy(text_instructions[instruction_count].args[2], args[2]);
                text_instructions[instruction_count].address = current_text_addr;
                instruction_count++;
                current_text_addr += 4;
            }
            else {
                strcpy(text_instructions[instruction_count].opcode, opcode);
                for (int i = 0; i < arg_count; i++) {
                    strcpy(text_instructions[instruction_count].args[i], args[i]);
                }
                text_instructions[instruction_count].address = current_text_addr;
                instruction_count++;
                current_text_addr += 4;
            }
        }
    }
    fclose(inFile);

    FILE* textOut = fopen(textPath, "w");
    if (textOut) {
        for (int i = 0; i < instruction_count; i++) {
            char op[16];
            char args[3][64];
            strcpy(op, text_instructions[i].opcode);
            for (int k = 0; k < 3; k++) strcpy(args[k], text_instructions[i].args[k]);

            if (strcmp(op, "la_lui") == 0) {
                uint32_t addr = get_label_address(args[1]);
                uint16_t top = (addr / 65536) % 65536;
                strcpy(op, "lui");
                sprintf(args[1], "%u", top);
            }
            else if (strcmp(op, "la_ori") == 0) {
                uint32_t addr = get_label_address(args[2]);
                uint16_t bottom = addr % 65536;
                strcpy(op, "ori");
                sprintf(args[2], "%u", bottom);
            }

            uint32_t encoded = encode_instruction(op, args, text_instructions[i].address);
            fprintf(textOut, "%08x\n", encoded);
        }
        fclose(textOut);
    }

    FILE* dataOut = fopen(dataPath, "w");
    if (dataOut) {
        for (int i = 0; i < data_byte_count; i += 4) {
            uint32_t word = 0;

            if (i + 0 < data_byte_count) word += (uint32_t)data_bytes[i + 0] * 1;
            if (i + 1 < data_byte_count) word += (uint32_t)data_bytes[i + 1] * 256;
            if (i + 2 < data_byte_count) word += (uint32_t)data_bytes[i + 2] * 65536;
            if (i + 3 < data_byte_count) word += (uint32_t)data_bytes[i + 3] * 16777216;

            fprintf(dataOut, "%08x\n", word);
        }
        fclose(dataOut);
    }

    return 0;
}