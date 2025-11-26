#include <iostream>
#include <cmath>
#include <vector>
#include <chrono>
#include <algorithm>
using namespace std;
using namespace std::chrono;

class question;
double fastest(vector<question> object, int n);
int i;

class question
{
   public:
       int answer, userAnswer, subtrahend, minuend, addend1, addend2;
       duration<double> questionTime;
       char symbol;

       question() //constructor
       {
           switch((rand() % 2) + 1)
           {
               case 1:
                   symbol = '-';
                   break;
               case 2:
                   symbol = '+';
                   break;
           }

           cout << "Question " << i + 1 << ":\n";
           if(symbol == '-')
           {
               subtrahend = (rand() % 10) + 1;
               minuend = (rand() % 10) + 1 + subtrahend;
               answer = minuend - subtrahend;
              
               cout << minuend << " " << symbol << " " << subtrahend << " = ";
           }
           else if(symbol == '+')
           {
               addend1 = (rand() % 10) + 1;
               addend2 = (rand() % 10) + 1;
               answer = addend1 + addend2;


               cout << addend1 << " " << symbol << " " << addend2 << " = ";
           }

           auto questionStart = high_resolution_clock::now();
           cin >> userAnswer;
           auto questionEnd = high_resolution_clock::now();
           questionTime = questionEnd - questionStart;
           cout << "Time: " << questionTime.count() << " seconds\n";
           //when works, move to output time only when correct answer
       }
};

int main()
{
   int points = 0, minusPoints = 0, deadTime = 0, questionNum;
   float accuracy;
   vector<question> object;

   cout << "Please enter the number of questions in your quiz: ";
   cin >> questionNum;
  
   auto quizStart = high_resolution_clock::now();
   for(i = 0; i < questionNum; i++)
   {
       object.push_back(question());
  
       if(object.at(i).userAnswer == object.at(i).answer)
       {
           cout << "CORRECT\n+1 point\n\n";
           points += 1;
       }
       else if(object.at(i).userAnswer != object.at(i).answer)
       {
           cout << "INCORRECT\n-1 point\nCorrect answer: " << object.at(i).answer << endl << endl;
           minusPoints += 1;
       }
   }
   auto quizEnd = high_resolution_clock::now();
   duration<double> quizTime = quizEnd - quizStart;
   accuracy = (points * 100) / questionNum;
   cout << "You completed " << questionNum << " problems in " << quizTime.count() - deadTime <<
       " seconds with " << accuracy << " percent accuracy.\n";
   if(questionNum != 1)
   {
       //cout << "Your average time with accuracy was " << average(object, questionNum) / questionNum << " seconds.\n";
       cout << "Your fastest time with acccuracy was " << fastest(object, questionNum) << " seconds.\n";
       //cout << "Your slowest time was " <<
   }
   cout << "You earned " << points << " points out of " << questionNum << " possible points and lost "
       << minusPoints << " points.\n";


   return 0;
}

/*float average(vector<question> object, int n)
{
   if(n = 0)
       return 0;
}*/

double fastest(vector<question> object, int n)
{
   if(n == 1)
       return object.at(0).questionTime.count();
   return min(object.at(n-1).questionTime.count(), fastest(object, n-1));
}