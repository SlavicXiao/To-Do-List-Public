#include<iostream>
#include<vector>
#include<string>
#include<fstream>

const int MAX = 10000;

void ValidInput(int& variable)
{
    std::cin >> variable;
        
    while (std::cin.fail())
    {
        std::cin.clear();
        std::cin.ignore(MAX,'\n');
        std::cout << "Invalid input, please try again: ";
        std::cin >> variable;
    }
}

//Functions
void Menu()
{
    system("cls");
    std::cout << "1. Add Task\n2. View Tasks\n3. Delete Task\n0.Exit\nWhat would you like to do: ";
}

void AddTask(std::vector<std::string>& tasks)
{
    std::string task;
    std::cin.ignore();
    do
    {
        std::getline(std::cin, task);
        tasks.push_back(task);
    }
    while(task != "0");
    tasks.pop_back();
}

void Load(std::vector<std::string>& v)
{
    std::ifstream ReadFile("SaveFile.txt");

    if(ReadFile.is_open())
    {
        std::string a;
        while(std::getline(ReadFile, a))
        {
            v.push_back(a);
        }
    }
    ReadFile.close();
}

void Save(std::vector<std::string> v)
{
    std::ofstream OutFile("SaveFile.txt");
    for(int i = 0; i < v.size(); i++)
    {
        OutFile << v[i] << "\n";
    }
    OutFile.close();
}

void PrintVector(std::vector<std::string>& vector)
{
    for(int i = 0; i < vector.size(); i++)
    {
        std::cout << i + 1 << " " << vector[i] << "\n";
    }
}

int main()
{
    char choice;
    Menu();
    choice = getchar();
    std::vector<std::string> tasks;

    Load(tasks);

    while (choice != '0')
    {
        switch (choice)
        {
            case '1': //Add Tasks
                system("cls");
                std::cout << "(0 to go back)Add a task:\n";
                AddTask(tasks);
                
                Menu();
                choice = getchar();
                std::cout << "\n";
                
                break;
            
            case '2': //View Tasks
                system("cls");
                std::cout << "(Anything to go back) Your tasks:\n";
                PrintVector(tasks);

                std::cin.ignore();
                getchar();

                Menu();
                choice = getchar();
                break;

            case '3': //Delete Tasks
                int a;
                do
                {
                    system("cls");
                    std::cout << "(0 To Return) Choose which task to delete:\n";
                    PrintVector(tasks);

                    if(tasks.size() <= 0)
                    {
                        std::cout << "\nThere is no tasks to delete!!\n";
                    }

                    ValidInput(a);
                    
                    //erase if input is not 0, if there are any tasks and if its not bigger than the size of this vector
                    if(a != 0 && tasks.size() != 0 && a <= tasks.size())
                    {
                        tasks.erase(tasks.begin() + a - 1);
                    }

                }while (a != 0);

                
                std::cin.ignore();
                Menu();
                choice = getchar();

                break;

            default:
                std::cout << "\nInvalid input, please try again: ";
                std::cin >> choice;
        }
    }

    Save(tasks);
    return 0;
}