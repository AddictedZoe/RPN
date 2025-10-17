#include<iostream>
#include<stack>
#include<sstream>
#include<string>
#include<vector>
#include<cmath>
#include<stdexcept>
#include<map>

class RPNCalculator{
private:
  std::stack<double> stack;
  std::vector<std::string> history;

  double fibonacci(int n){
    if(n < 0) throw std::invalid_argument("斐波那契数列索引不能为负数");
    if(n == 0) return 0;
    if(n == 1) return 1;

    double a = 0, b = 1;
    for(int i = 2; i <= n; i ++)
    {
      double temp = a + b;
      a = b;
      b = temp;
    }
    return b;
  }
  double pascal(int row, int col){
    if(row < 0 || col < 0 || col > row){
      throw std::invalid_argument("杨辉三角坐标无效");
    }
    double result = 1;
    for(int i = 1; i <= col ;i++){
      result = result *(row - i + 1) / i;
    }
    return result;
  }
public:
  void push(double value){
    stack.push(value);
  }
  double pop(){
    if(stack.empty()){
      throw std::runtime_error("错误：栈为空");
    }
    double value = stack.top();
    stack.pop();
    return value;
  }
  void clear(){
    while(!stack.empty())
    {
      stack.pop();
    }
  }
  void displayStack(){
    if(stack.empty())
    {
      std::cout << "栈：【空】"  << std::endl;
      return;
    }
    std::stack<double> temp = stack;
    std::vector<double> elements;

    std::cout << "栈：";
    while(!temp.empty()){
      elements.push_back(temp.top());
      temp.pop();
    }
    for(auto it = elements.rbegin(); it != elements.rend(); ++it){
      std::cout << *it << " ";
    }
    std::cout << std::endl;
  }
  void calculate(const std::string& operation)
  {
    if (operation == "+"){
      if(stack.size() < 2) throw std::runtime_error("错误：需要两个操作数");
      double b = pop();
      double a = pop();
      push(a + b);
    }
    else if (operation == "-") {
      if(stack.size() < 2) throw std::runtime_error("错误：需要两个操作数");
      double b = pop();
      double a = pop();
      push(a - b);
    }
    else if (operation == "*"){
      if(stack.size() < 2) throw std::runtime_error("错误：需要两个操作数");
      double b = pop();
      double a = pop();
      push(a * b);
    }
    else if (operation == "/"){
      if(stack.size() < 2) throw std::runtime_error("错误：需要两个操作数");
      double b = pop();
      if(b == 0) throw std::runtime_error("错误：除零错误");
      double a = pop();
      push(a / b);
    }
    else if (operation == "sqrt"){
      if (stack.empty()) throw std::runtime_error("错误：需要一个操作数");
      double a = pop();
      if(a < 0) throw std::runtime_error("错误：负数不能开平方根");
      push(std::sqrt(a));
    }
    else if (operation == "pow") {
      if(stack.size() < 2) throw std::runtime_error("错误：需要两个操作数");
      double exponent = pop();
      double base = pop();
      push(std::pow(base,exponent));
    }
    else if (operation == "fib") {
      if(stack.empty()) throw std::runtime_error("错误:需要一个操作数");
      double n = pop();
      if(n != std::floor(n)) throw std::runtime_error("错误：斐波那契数列索引必须是整数");
      push(fibonacci(static_cast<int>(n))); 
    }
    else if (operation == "pascal") {
      if (stack.size() < 2) throw std::runtime_error("错误：需要两个操作数");
      double col = pop();
      double row = pop();
      if(row != std::floor(row) || col != std::floor(col)){
        throw std::runtime_error("错误：杨辉三角坐标必须是整数");
      }    
      push(pascal(static_cast<int>(row), static_cast<int>(col)));
    }
    else if (operation == "sin") {
      if(stack.empty()) throw std::runtime_error("错误：需要一个操作数");
      double a = pop();
      push(std::sin(a * M_PI / 180.0));
    }
    else if (operation == "cos") {
      if(stack.empty()) throw std::runtime_error("错误：需要一个操作数");
      double a = pop();
      push(std::cos(a * M_PI / 180.0));
    }
    else if(operation == "tan")
    {
      if(stack.empty()) throw std::runtime_error("错误:需要一个操作数");
      double a = pop();
      push(std::tan(a * M_PI / 180.0));
    }
    else {
      throw std::invalid_argument("错误：未知操作数 ‘" + operation + "’");
    }
    history.push_back(operation);
  }
  void processExpression(const std::string& expression){
    std::istringstream iss(expression);
    std::string token;

    while(iss >> token){
      if(token == "clear"){
        clear();
        std::cout << "栈已空" << std::endl;
      }
      else if (token == "stack"){
        displayStack();
      }
      else if (token == "history"){
        std::cout << "操作历史";
        for(const auto& op : history){
          std::cout << op << " ";
        }
        std::cout << std::endl;
      }
      else{
        try{
          double value = std:: stod(token);
          push(value);
        }
        catch(const std::invalid_argument&){
          try{
            calculate(token);
          }
          catch(const std::exception& e){
            std::cout<< e.what() << std::endl;
            return;
          }
        }
      }
    }
    if(!stack.empty()){
      std::cout << "结果" << stack.top() << std::endl;
    }
  }
  void showHelp(){
      std::cout << "\n=== RPN计算器使用说明 ==="  << std::endl;
      std::cout << "基本操作：+，-，*，/" << std::endl;
      std::cout << "数学函数：sqrt,pow,sin,cos,tan" << std::endl;
      std::cout << "特殊操作" << std::endl;
      std::cout << "   fib  - 计算斐波那契数列第n项" << std::endl;
      std::cout << " pascal - 计算杨辉三角指定位置的值（行，列）" << std::endl;
      std::cout << "控制命令：" << std::endl;
      std::cout << " clear  - 清空栈" << std::endl;
      std::cout << "history - 显示操作历史" << std::endl;
      std::cout << "  help  - 显示此帮助" << std::endl;
      std::cout << " q      - 退出程序" << std::endl;
      std::cout << "示例：‘5 5 * 2 +’ 结果为 27" << std::endl;
      std::cout << "==========================\n" << std::endl;
  }
};
int main(){
  RPNCalculator calc;
  std::string input;
  std::cout << "C++ RPN 计算器" << std::endl;
  std::cout << "输入 ‘help’查看使用说明，‘q’退出" << std::endl;

  while(true){
    std::cout << ">";
    std::getline(std::cin,input);

    if(input == "q" || input == "quit"){
      break;
    }
    else if (input == "help") {
      calc.showHelp();
    }
    else if (!input.empty()) {
      calc.processExpression(input);
      
    }
  }
  std::cout << "感谢使用RPN计算器！" << std::endl;
  return 0;
}
