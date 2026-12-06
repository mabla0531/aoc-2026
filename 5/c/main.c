#include "../../vec.h" // FINALLY
#include <stdio.h>
#include <string.h>

#define LIMIT 10000

enum InstructionKind { Change, Multiply, Value, Divide, Backspace, Octalize };

typedef struct Instruction {
    enum InstructionKind kind;
    int primary_number;
    int secondary_number;
} Instruction;

typedef Vec(Instruction) InstructionVec;
impl_init(Instruction, InstructionVec);
impl_push(Instruction, InstructionVec);
impl_pop(Instruction, InstructionVec);
impl_get(Instruction, InstructionVec);

int octalize(int n) {
    int result = 0;
    int place = 1;
    while (n > 0) {
        result += (n % 8) * place;
        place *= 10;
        n /= 8;
    }
    return result;
}

int change_digit(int n, int from, int to) {
    if (n == 0)
        return from == 0 ? to : 0;
    int result = 0;
    int place = 1;
    while (n > 0) {
        int digit = n % 10;
        if (digit == from)
            digit = to;
        result += digit * place;
        place *= 10;
        n /= 10;
    }
    return result;
}

int calculate(int primary, Instruction* applicator) {
    int num = primary;
    if (applicator != NULL) {
        switch (applicator->kind) {
        case Change:
            num = change_digit(
                num, applicator->primary_number, applicator->secondary_number
            );
            break;
        case Multiply:
            num *= applicator->primary_number;
            break;
        case Value:
            num *= 10;
            num += applicator->primary_number;
            break;
        case Divide:
            num /= applicator->primary_number;
            break;
        case Backspace:
            num /= 10;
            break;
        case Octalize:
            num = octalize(num);
            break;
        }
    }
    return num;
}

char* produce_number_results_secondpart(InstructionVec* instructions) {
    char* seen = calloc(LIMIT, sizeof(char));
    int* stack = malloc(sizeof(int) * LIMIT);
    int top = 0;
    seen[0] = 1;
    stack[top++] = 0;
    while (top > 0) {
        int n = stack[--top];
        for (int i = 0; i < instructions->len; i++) {
            int next = calculate(n, InstructionVec_get(instructions, i));
            if (next < 0 || next >= LIMIT || seen[next])
                continue;
            seen[next] = 1;
            stack[top++] = next;
        }
    }

    free(stack);
    return seen;
}

/// despite its name, this actually should be a bool array. It is fixed to max
/// idx 9 + 9 + 9 as that is the largest representable number based on the input
/// given in the problem.
char* produce_number_results_firstpart(InstructionVec* instructions) {
    char* values = calloc(1000, sizeof(char));
    for (int i = 0; i < instructions->len; i++) {
        Instruction* primary = InstructionVec_get(instructions, i);
        int one = calculate(0, primary);
        values[one] = 1;
        for (int j = 0; j < instructions->len; j++) {
            Instruction* secondary = InstructionVec_get(instructions, j);
            int two = calculate(one, secondary);
            values[two] = 1;
            for (int k = 0; k < instructions->len; k++) {
                Instruction* tertiary = InstructionVec_get(instructions, k);
                int three = calculate(two, tertiary);
                values[three] = 1;
            }
        }
    }

    return values;
}

InstructionVec* parse_instructions(StringVec* input) {
    InstructionVec* instructions = InstructionVec_init();
    for (int i = 0; i < input->len; i++) {
        char* current_str = *StringVec_get(input, i);
        Instruction current = {0};

        if (current_str[0] == '*') {
            current.kind = Multiply;
            current.primary_number = current_str[1] - '0';
        } else if (current_str[0] == '/') {
            current.kind = Divide;
            current.primary_number = current_str[1] - '0';
        } else if (current_str[0] == 'o') {
            current.kind = Octalize;
        } else if (current_str[0] == 'b') {
            current.kind = Backspace;
        } else if (current_str[1] == '-' && current_str[2] == '>') {
            current.kind = Change;
            current.primary_number = current_str[0] - '0';
            current.secondary_number = current_str[3] - '0';
        } else {
            current.kind = Value;
            current.primary_number = current_str[0] - '0';
        }
        InstructionVec_push(instructions, current);
    }
    return instructions;
}

StringVec* input_to_vec(char* input) {
    StringVec* instructions = StringVec_init();

    // can only be at most 4 based on input, this is sloppy I'm aware
    char current_instruction[4] = {0};
    int cur_ins_idx = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == '[') {
            cur_ins_idx = 0;
        } else if (input[i] == ']') {
            char* temp = malloc(sizeof(char) * 4);
            memcpy(temp, &current_instruction, 4);
            StringVec_push(instructions, temp);
            memset(current_instruction, 0, sizeof(current_instruction));
        } else if (input[i] == ' ') {
            continue;
        } else {
            current_instruction[cur_ins_idx++] = input[i];
        }
    }

    return instructions;
}

int main(void) {
    char* input_nah_no_file_today =
        "[0->7] [*7] [1->9] [*6] [1] [6] [/3] [bksp] [oct]";
    // char* input_nah_no_file_today = "[9] [*9] [/2] [1->9] [oct] [bksp]";

    StringVec* instructions_strs = input_to_vec(input_nah_no_file_today);
    InstructionVec* instructions = parse_instructions(instructions_strs);
    char* produceable_number_results_firstpart =
        produce_number_results_firstpart(instructions);
    char* produceable_number_results_secondpart =
        produce_number_results_secondpart(instructions);

    int rolling_sum_first = 0;
    for (int i = 0; i < 1000; i++) {
        if (produceable_number_results_firstpart[i] != 0) {
            rolling_sum_first += i;
        }
    }

    int rolling_sum_second = 0;
    for (int i = 0; i < LIMIT; i++) {
        if (produceable_number_results_secondpart[i] != 0) {
            rolling_sum_second += i;
        }
    }

    printf("Produced numbers sum w/ 3-bound: %d\n", rolling_sum_first);
    printf("Produced numbers sum w/ unbound: %d\n", rolling_sum_second);
    return 0;
}
