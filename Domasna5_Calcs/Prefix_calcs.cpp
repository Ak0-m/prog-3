#include <iostream>
#include <stack>
#include <string>

bool check_size(std::stack<float> &q)
{
    return q.size() >= 2;
}

float PN_calc(std::string const &exp)
{
    float val1, val2;
    std::stack<float> vals;
    for (int i = exp.size() - 1; i > -1; --i)
    {
        if (exp[i] == ' ')
        {
            continue;
        }
        if (exp[i] >= '0' && exp[i] <= '9')
        {
            std::string num;
            bool has_dec = 0;
            for (; i > -1; --i)
            {
                if (exp[i] >= '0' && exp[i] <= '9')
                {
                    num = exp[i] + num;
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
                        num = exp[i] + num;
                    }
                }
                else
                {
                    ++i;
                    break;
                }
            }
            vals.push(stof(num));
        }
        else
        {
            if (check_size(vals))
            {
                val1 = vals.top();
                vals.pop();
                val2 = vals.top();
                vals.pop();
                switch (exp[i])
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
                default:
                    std::cout << "INVALID (UNKOWN NUMBER)";
                    exit(0);
                }

                vals.push(val1);
            }
            else
            {
                std::cout << "INVALID (NOT ENOUGH VALUES)";
                exit(0);
            }
        }
    }

    return vals.top();
}

int main()
{
    std::cout << "calculator: " << PN_calc("+ * - / * + 3 5 - 7 2 4 10 / 6 2 3 9") << " expected value: 3\n";
    std::cout << "calculator: " << PN_calc("+ / * - + * / / / 500 2 5 5 2 3 7 4 2 11") << " expected value: 43\n";
    std::cout << "calculator: " << PN_calc("- + / * - / * + 12 3 4 6 5 8 2 14 7") << " expected value: 27\n";
    std::cout << "calculator: " << PN_calc("+ / - * / + - / 1000 10 * 5 2 * 3 3 4 7 12 5 20")
              << " expected value: 52.25\n";
    std::cout << "calculator: " << PN_calc("* / - + * + 1 2 + 3 4 * + 5 6 + 7 8 9 2 + 10 11")
              << " expected value: 1858.5\n";
    return 0;
}
