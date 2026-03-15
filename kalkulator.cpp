#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;

#define max_length 11

struct Stack {
    char data_stack;
    struct Stack* link_stack;
} *top = NULL;

struct Stackintiger {
    int data_stack_int;
    struct Stackintiger* link_stack_int;
} *top_int = NULL;

struct Type {
    int data;
    bool isoperator;
    Type(int a) :data(a), isoperator(false) { }
    Type(int a, bool b) :data(a), isoperator(b) {}
};



struct Node {
    Type data;
    struct Node* next;
};

void append(struct Node** head_ref, Type new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    struct Node* last = *head_ref;

    new_node->data = Type(new_data);
    new_node->next = NULL;

    if (*head_ref == NULL) {
        *head_ref = new_node;
        return;
    }

    while (last->next != NULL)
        last = last->next;

    last->next = new_node;
    return;
}

int isEmpty() {
    if (top == NULL)
        return 1;
    else
        return 0;
}

int isEmptyint() {
    if (top_int == NULL)
        return 1;
    else
        return 0;
}

int pop() {
    struct Stack* temp;
    int val;
    if (isEmpty())
    {
        exit(1);
    }
    temp = top;
    val = temp->data_stack;
    top = top->link_stack;
    free(temp);
    temp = NULL;
    return val;
}

int popint() {
    struct Stackintiger* temp;
    int val;
    if (isEmptyint())
    {
        exit(1);
    }
    temp = top_int;
    val = temp->data_stack_int;
    top_int = top_int->link_stack_int;
    free(temp);
    temp = NULL;
    return val;
}

void push(char data) {
    struct Stack* newNode = new Stack;

    if (newNode == NULL) {
        exit(1);
    }
    newNode->data_stack = data;
    newNode->link_stack = top;
    top = newNode;
}

void pushint(int data) {
    struct Stackintiger* newNode_int = new Stackintiger;

    if (newNode_int == NULL) {
        exit(1);
    }
    newNode_int->data_stack_int = data;
    newNode_int->link_stack_int = top_int;
    top_int = newNode_int;
}

void printsecondstack() {
    struct Stackintiger* temp_int;
    temp_int = top_int;
    if (isEmptyint())
    {
        exit(1);
    }
    while (temp_int) {
        printf("%d ", temp_int->data_stack_int);
        temp_int = temp_int->link_stack_int;
    }
    printf("\n");
}

int character_value(char symbol) {
    switch (symbol)
    {
    case '.':
        return -1;
    case ')':
        return 5;
    case 'N':
        return 3;
    case 'I':
        return 4;
    case 'M':
        return 4;
    case 'm':
        return 4;
    case '*':
        return 2;
    case '/':
        return 2;
    case '+':
        return 1;
    case '-':
        return 1;
    default:
        return 0;
    }
}

void deleteStack() {
    struct Stack* temp;
    while (top != NULL) {
        temp = top;
        top = top->link_stack;
        delete temp;
    }
    struct Stackintiger* temp_int;
    while (top_int != NULL) {
        temp_int = top_int;
        top_int = top_int->link_stack_int;
        delete temp_int;
    }
}

void compareOperators(char input_operator, struct Node** head_ref) {
    if (isEmpty()) {
        push(input_operator);
        return;
    }

    char top_operator = top->data_stack;
    char input_value = character_value(input_operator);
    char top_value = character_value(top_operator);

    if (top_operator == 'N' && input_operator == 'N') {
        push(input_operator);
        return;
    }

    if (input_value > top_value) {
        push(input_operator);
        return;
    }

    Type type(pop(), true);
    append(head_ref, type);

    while (!isEmpty()) {
        top_operator = top->data_stack;
        top_value = character_value(top_operator);
        if (input_value <= top_value && top_operator != '(') {
            type = Type(pop(), true);
            append(head_ref, type);
        }
        else {
            break;
        }
    }

    push(input_operator);
}


void transferOperatorsToListUntilOpenParenthesis(struct Node** head_ref) {
    if (isEmpty())
        return;

    while (!isEmpty()) {
        char data = pop();
        if (data == '(') {
            if (!isEmpty() && (top->data_stack == 'N' || top->data_stack == 'I')) {
                Type type(pop(), true);
                append(head_ref, type);
            }
            else if (!isEmpty() && (top->data_stack == 'M' || top->data_stack == 'm')) {
                Type type(pop(), true);
                append(head_ref, type);
                int size = popint();
                append(head_ref, size);
            }
            break;
        }
        Type type(data, true);
        append(head_ref, type);
    }
}

void transferOperatorsToListcomma(struct Node** head_ref) {
    if (isEmpty())
        return;

    while (!isEmpty() && top->data_stack != '(') {
        char data = pop();
        Type type(data, true);
        append(head_ref, type);
    }
}

void evaluate(struct Node** head_ref, int& loop, bool& errorOccurred, char operatorminmax) {
    int operand1, operand2, operand3;
    int numberofelements;
    int max_value, min_value;
    char operation;
    if (operatorminmax != 0)
    {
        operation = operatorminmax;
        numberofelements = (*head_ref)->data.data;
    }
    else
    {
        operation = (char)(*head_ref)->data.data;
    }

    if (operation == '+' || operation == '-' || operation == '*' || operation == '/')
    {
        operand2 = popint();
        operand1 = popint();
    }
    else if (operation == 'N')
    {
        operand1 = popint();
    }
    else if (operation == 'I')
    {
        operand1 = popint();
        operand2 = popint();
        operand3 = popint();
    }
    int result;
    switch (operation) {
    case '+':
        result = operand1 + operand2;
        pushint(result);
        break;
    case '-':
        result = operand1 - operand2;
        pushint(result);
        break;
    case '*':
        result = operand2 * operand1;
        pushint(result);
        break;
    case '/':
        if (operand2 == 0) {
            cout << "ERROR";
            errorOccurred = true;
            loop++;
        }
        else {
            result = operand1 / operand2;
            pushint(result);
        }
        break;
    case 'N':
        result = -operand1;
        pushint(result);
        break;
    case 'I':
        if (operand3 > 0)
        {
            pushint(operand2);
        }
        else
        {
            pushint(operand1);
        }
        break;
    case 'M':
        max_value = popint();
        for (int i = 1; i < numberofelements; i++) {
            int current_value = popint();
            if (current_value > max_value) {
                max_value = current_value;
            }
        }
        pushint(max_value);
        break;
    case 'm':
        min_value = popint();
        for (int i = 1; i < numberofelements; i++) {
            int current_value = popint();
            if (current_value < min_value) {
                min_value = current_value;
            }
        }
        pushint(min_value);
        break;
    }
}

void increaseTopValue(int value) {
    if (top_int != NULL) {
        top_int->data_stack_int += value;
    }
}

int main() {
    int howmanyinputs;
    cin >> howmanyinputs;
    for (int i = 0; i < howmanyinputs; ) {
        char input[max_length];
        int output = 0;
        struct Node* head = NULL;
        bool errorOccurred = false;
        char operatorminmax;

        while (true) {
            cin >> input;
            if (input[0] == '.') {
                compareOperators(input[0], &head);
                break;
            }
            else if (input[0] >= '0' && input[0] <= '9') {
                output = atoi(input);
                append(&head, output);
            }
            else if (input[0] == '+' || input[0] == '-' || input[0] == '*' || input[0] == '/' || input[0] == 'N') {
                compareOperators(input[0], &head);
            }
            else if (input[0] == 'I') {
                compareOperators(input[0], &head);
                increaseTopValue(-2);
            }
            else if (input[0] == '(') {
                push(input[0]);
            }
            else if (input[0] == ')') {
                transferOperatorsToListUntilOpenParenthesis(&head);
            }
            else if (input[0] == ',')
            {
                transferOperatorsToListcomma(&head);
                increaseTopValue(1);
            }
            else if (input[0] == 'M') {
                if (input[1] == 'A')
                {
                    pushint(1);
                    compareOperators(input[0], &head);
                }
                else if (input[1] == 'I')
                {
                    pushint(1);
                    compareOperators('m', &head);
                }
            }
        }
        struct Node* current = head;

        while (current != NULL) {
            if (current->data.isoperator) {
                if (current->data.data == 'I') {
                    cout << "IF ";
                }
                else if (current->data.data == 'M') {
                    cout << "MAX";
                    current = current->next;
                    cout << current->data.data << " ";
                }
                else if (current->data.data == 'm') {
                    cout << "MIN";
                    current = current->next;
                    cout << current->data.data << " ";
                }
                else {
                    cout << (char)current->data.data << " ";
                }
            }
            else {
                cout << current->data.data << " ";
            }
            current = current->next;
        }
        cout << endl;
        while (head != NULL && !errorOccurred) {
            operatorminmax = 0;
            if (head->data.isoperator) {
                if (head->data.data == 'I')
                {
                    cout << "IF ";
                }
                else if (head->data.data == 'M') {
                    cout << "MAX";
                    operatorminmax = head->data.data;
                    head = head->next;
                    cout << head->data.data << " ";
                }
                else if (head->data.data == 'm') {
                    cout << "MIN";
                    operatorminmax = head->data.data;
                    head = head->next;
                    cout << head->data.data << " ";
                }
                else
                {
                    cout << (char)head->data.data << " ";
                }

                printsecondstack();
                evaluate(&head, i, errorOccurred, operatorminmax);
                if (errorOccurred) {
                    break;
                }
            }
            else {
                pushint(head->data.data);
            }
            head = head->next;
        }
        if (!errorOccurred) {
            printsecondstack();
            i++;
        }
        deleteStack();
        cout << endl;
    }
    return 0;
}