#include<string>
#include<iostream>
#include<fstream>
#include <iomanip> // Для setw, left/right

#include <chrono>
#include <thread>

class BattTools{
public:
    static std::string battStatus(){
        std::string lighning;
        std::string bat_status_str;
        std::ifstream bat_stream ("/sys/class/power_supply/BAT1/status");
        if(!bat_stream.is_open()) std::cerr << "Can't open \033[31m /sys/class/power_supply/BAT1/status\033[0m file\n";
        if (std::getline(bat_stream, bat_status_str)){
            if(bat_status_str == "Charging") {
                lighning = "\033[7m\033[32m⚡Charging    \033[0m\033[27m";
            }else if(bat_status_str == "Not charging"){
                lighning = "\033[7m\033[37m⚡Not charging\033[0m\033[27m";
            }else{
                lighning = "\033[7m\033[31m⚡Discharging \033[0m\033[27m";
            }
        }
        return lighning;
    }

    static void battMetre(){
        int bat_cap;
        std::string bat_cap_str;
        std::ifstream bat_stream ("/sys/class/power_supply/BAT1/capacity");
        int n = 10;
        std::string bat;
        if(!bat_stream.is_open()) std::cerr << "Can't open \033[31m /sys/class/power_supply/BAT1/capacity\033[0m file\n";
        if (std::getline(bat_stream, bat_cap_str)){
            bat_cap = std::stoi(bat_cap_str);
            for(int i = 0; i < bat_cap / 10; ++i){
                if(bat_cap < 20){
                    bat += "\033[31m█\033[0m";
                }else if(bat_cap >= 20 && bat_cap < 60){
                    bat += "\033[33m█\033[0m";
                } else{
                    bat += "\033[32m█\033[0m";
                }
            }

            std::cout << "\rBattery Capacity: " << bat << ": " << bat_cap << "% -- " << battStatus() << std::flush;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
};

int main(){
    while(true){
      BattTools::battMetre();
    }
    return 0;
}

//* reset             0  (everything back to normal)
//* bold/bright       1  (often a brighter shade of the same colour)
//* underline         4
//* inverse           7  (swap foreground and background colours)
//* bold/bright off  21
//* underline off    24
//* inverse off      27

//*          foreground background
//* black        30         40
//* red          31         41
//* green        32         42
//* yellow       33         43
//* blue         34         44
//* magenta      35         45
//* cyan         36         46
//* white        37         47
