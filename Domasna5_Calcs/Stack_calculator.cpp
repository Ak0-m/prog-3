#include <iostream>
#include <stack>
#include <string>

void calculate(std::stack<float> &vals, std::stack<char> &ops)
{
    bool up_to_par = 0;
    if (ops.top() == ')')
    {
        up_to_par = 1;
        ops.pop();
    }

    char op = 0;
    float val1, val2;
    while (!ops.empty())
    {
        if (ops.top() == '(')
        {
            if (up_to_par)
            {
                ops.pop();
            }
            return;
        }
        else
        {
            char t = ops.top();
            if ((op == '*' || op == '/') && (t == '+' || t == '-') && up_to_par == 0)
            {
                return;
            }
            if (vals.size() < 2)
            {
                std::cout << "INVALID (NOT ENOUGH VALUES)\n";
                std::exit(0);
            }
            val2 = vals.top();
            vals.pop();
            val1 = vals.top();
            vals.pop();
            ops.pop();
            op = t;

            switch (op)
            {
            case '+':
                val1 += val2;
                break;
            case '-':
                val1 -= val2;
                break;
            case '*':
                val1 *= val2;
                break;
            case '/':
                if (val2 == 0)
                {
                    std::cout << "INVALID (DIVISION WITH 0)";
                    exit(0);
                }
                val1 /= val2;
                break;
            }

            vals.push(val1);
        }
    }
}

float shunting_calc(std::string const &exp)
{
    std::stack<float> vals;
    std::stack<char> ops;

    ops.push('(');

    for (int i = 0; i < exp.size(); ++i)
    {

        if (exp[i] >= '0' && exp[i] <= '9')
        {
            std::string num;
            bool has_dec = 0;
            for (; i < exp.size(); ++i)
            {
                if (exp[i] >= '0' && exp[i] <= '9')
                {
                    num += exp[i];
                }
                else if (exp[i] == '.')
                {
                    if (has_dec == 1)
                    {
                        std::cout << "INVALID";
                        return 0;
                    }
                    else
                    {
                        has_dec = 1;
                        num += exp[i];
                    }
                }
                else
                {
                    --i;
                    break;
                }
            }
            vals.push(stof(num));
        }
        else
        {
            switch (exp[i])
            {
            case '+':
                if (ops.top() != ')')
                {
                    ops.push(')');
                    calculate(vals, ops);
                    ops.push('(');
                }
                ops.push('+');
                break;
            case '-':
                if (ops.top() != ')')
                {
                    ops.push(')');
                    calculate(vals, ops);
                    ops.push('(');
                }
                ops.push('-');
                break;
            case '*':
                if (ops.top() == '*' || ops.top() == '/')
                {
                    calculate(vals, ops);
                }
                ops.push('*');
                break;
            case '/':
                if (ops.top() == '*' || ops.top() == '/')
                {
                    calculate(vals, ops);
                }
                ops.push('/');
                continue;
            case '(':
                ops.push('(');
                break;
            case ')':
                ops.push(')');
                calculate(vals, ops);
                break;
            default:
                std::cout << "INVALID (UNKOWN NUMBER)";
                exit(0);
            }
        }
    }

    while (!ops.empty())
    {
        ops.push(')');
        calculate(vals, ops);
    }

    return vals.top();
}

int main()
{
    std::cout << "calculator: " << shunting_calc("((15+5)/4)*(10-3)+2.5") << " expected value: 37.5\n";
    std::cout << "calculator: " << shunting_calc("100/(2.5*(4+6))-12/3+8") << " expected value: 8\n";
    std::cout << "calculator: " << shunting_calc("(((3+7)*2-5)/3)*(4+1.5)") << " expected value: 27.5\n";
    std::cout << "calculator: " << shunting_calc("50-(6*(3+2)-10)/4+1.25") << " expected value: 46.25\n";
    std::cout << "calculator: " << shunting_calc("((8.5+1.5)*3-(12/4+2))/(5*0.5)") << " expected value: 10\n";

    return 0;
}
