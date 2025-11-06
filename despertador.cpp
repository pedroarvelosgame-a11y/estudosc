#include <iostream>
#include <array>
#include <string>
#include <thread>
#include <chrono>
#include <windows.h>
#include <conio.h>

using namespace std;

struct Horario 
{
    int dia, hora, minuto, segundo;
};

Horario verificarHorario()
{
    time_t tempo = time(0);
    tm horarioLocal = *localtime(&tempo);
    
    Horario tempoAtual;
    tempoAtual.dia = horarioLocal.tm_wday;
    tempoAtual.hora = horarioLocal.tm_hour;
    tempoAtual.minuto = horarioLocal.tm_min;
    tempoAtual.segundo = horarioLocal.tm_sec;
    return tempoAtual;
}

int main()
{
    
    
    Horario despertar;
    Horario horarioAtual = verificarHorario();
    string diaSemana;
    
    cin >> diaSemana;
    
    array <string, 7 > semana = { "domingo", "segunda", "terca", "quarta", "quinta", "sexta", "sabado" };
    
    int y = 0;
    
    for(string x : semana) 
    {
        
        if(diaSemana == x) 
        {
            despertar.dia = y;
        }
        y++;
    }
   
    cin >> despertar.hora >> despertar.minuto;
    cout << "despertar: " << despertar.dia << " " << despertar.hora << " " << despertar.minuto << endl;
    cout << "atual: " << horarioAtual.dia << " " << horarioAtual.hora << " " << horarioAtual.minuto << endl;
    
    if(despertar.hora >= 24 || despertar.minuto >= 60) 
    {
        cout << "esse horario não existe! ";
        return 0;
    }
   
    
    
    while(despertar.dia != horarioAtual.dia || despertar.hora != horarioAtual.hora || despertar.minuto != horarioAtual.minuto)
    {
        
        if(horarioAtual.segundo == 0)
        {
            this_thread::sleep_for(chrono::seconds(60));
            horarioAtual = verificarHorario();
            
        }
        else
        {
            this_thread::sleep_for(chrono::seconds(1));
            horarioAtual = verificarHorario();
            
        }
    }
    cout << "aperte ENTER para parar: ";
    // Beep in a loop until the user presses the Enter key.
    // _kbhit() detects a keypress and _getch() reads it without echo.
    // On Windows, Enter is returned as '\r' (13). Ignore other keys.
    int ch = 0;
    while (true)
    {
        Beep(1000, 1000);
        if (_kbhit()) {
            ch = _getch();
            if (ch == '\r' || ch == '\n') {
                break;
            }
            // if special key (0 or 224), consume the next byte
            if (ch == 0 || ch == 224) {
                (void)_getch();
            }
        }
    }
    return 0;
}