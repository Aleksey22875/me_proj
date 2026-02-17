#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include <string>
#include <fstream>

struct Task
{
    int id;
    std::string text;
    bool done;

    Task(int i, std::string t, bool d) : id(i), text(std::move(t)), done(d) {}
};

struct Event
{
    std::string typ;
    int id;
    std::string text;
    bool done;
    Event(std::string t, int i, std::string tex, bool d) : typ(t), id(i), text(tex), done(d) {} 
};

class TaskMG
{
private:
    std::vector<Task> tasks;
    int next_id = 1;

public:

    void savetofile()
    {
        std::ofstream outputFile("data.txt");

        if(!outputFile.is_open())
        {
            std::cerr << "Error opening file!" << std::endl;
            return;
        }
        

        for(auto& tas : tasks)
        {
            outputFile << tas.id 
            << " | " << tas.text 
            << " | " << (tas.done ? "1" : "0") << std::endl;

        }
        outputFile.close();
    }

    void loadfromfile()
    {
        std::ifstream inputFile("data.txt");
        if(!inputFile.is_open())
        {
            std::cerr << "Error opening file!" << std::endl;
            return;
        }

        std::string line;
        int idd;
        std::string tet;
        int done;

        while(std::getline(inputFile, line))
        {
            
            size_t pos1 = line.find('|');
            size_t pos2 = line.find('|', pos1 + 1);
            idd = std::stoi(line.substr(0, pos1));
            tet = line.substr((pos1 + 1), pos2 - (pos1 + 1));
            done = std::stoi(line.substr(pos2 + 1));
            tasks.emplace_back(idd, tet, done);
            if(next_id <= idd) next_id = idd + 1;
        }
    }

    void add(std::string text)
    {
        tasks.emplace_back(next_id++, std::move(text), false);
        std::cout << "Задача добавлена!\n"
                  << std::endl;
        savetofile();
    }

    void list()
    {
        if (tasks.size() != 0)
        {
            for (const auto &task : tasks)
            {
                std::cout << "ID: " << task.id << " | Название: " << task.text << " | статус: " << (task.done ? "Выполнена" : "В процесс") << std::endl;
            }
        }else
        {
            std::cout << "Список задач пуст\n";
        }
    }

    void done(int id)
    {
        auto it = std::find_if(tasks.begin(), tasks.end(), [id](const Task &tas)
                               { return tas.id == id; });

        if (it != tasks.end())
        {
            it->done = true;
            std::cout << "ID: " << id << " | Задача выполнена! |\n"
                      << std::endl;
        }
        else
        {
            std::cout << "ID: " << id << " | Задача не найдена! |\n"
                      << std::endl;
        }
        savetofile();
    }

    void remove(int id)
    {

        auto it = std::find_if(tasks.begin(), tasks.end(), [id](const Task &tas)
                               { return tas.id == id; });

        if (it == tasks.end())
        {
            std::cout << "ID: " << id << " | Задача не найдена! |\n"
                      << std::endl;
        }
        else
        {
            tasks.erase(it);
            std::cout << "ID: " << id << " | Задача удалена! |\n"
                      << std::endl;
        }
        savetofile();
    }

};

int main()
{
    setlocale(LC_ALL, "RU");
    TaskMG tasks;
    tasks.loadfromfile();
    while (true)
    {
        std::cout << "Введите команду: ";
        std::string line;
        std::string command;
        std::string argument;
        getline(std::cin, line);
        // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        size_t indx = line.find(' ');
        if (indx == std::string::npos && line.size() != 0)
        {
            command = line;
            // std::cout << "Неизвестная комманда!\n\n";
        }
        else
        {
            command = line.substr(0, indx);
            argument = line.substr(indx + 1);
        }
        if (command == "add")
        {
            tasks.add(argument);
        }
        else if (command == "list")
        {
            tasks.list();
            
        }
        else if (command == "exit")
        {
            std::cout << "Программа завершена. До свидания!\n";
            break;
        }
        else if (command == "remove")
        {
            tasks.remove(std::stoi(argument));
        }
        else if (command == "done")
        {
            tasks.done(std::stoi(argument));
        }

    }

}