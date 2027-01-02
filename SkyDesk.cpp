// SkyDesk - Airline Ticket Booking System | PF Lab, IST Islamabad
// Muhammad Rumaan (260201080)  | Hajra Asif (260201014)
// Aroosh Aamir (260201055)     | Somia Iqbal (260201018)

// PART 1 - Muhammad Rumaan | Flights, buttons and main loop
#include <raylib.h>
#include <string>
#include <fstream>
using namespace std;

// The same index in each array describes the same flight.
string city[4]={"Karachi","Lahore","Skardu","Karachi"};
string code[4]={"SD101","SD202","SD303","SD104"};
string depart[4]={"08:30","10:15","12:40","17:00"};
int fare[4]={18000,12500,22000,19500};
string owner[4][36]; // An empty name means the seat is free.
int flight=0;
int seat=-1; // No seat selected yet.
int screen=1; // 1 = flights, 2 = seats, 3 = ticket
string name="";
string msg="";
bool asking=false;

// These functions are written further down the file.
void seats();
void booking();
void ticket();
void load();

// A click counts only inside the box.
bool clicked(int x,int y,int w,int h){
    int mx=GetMouseX();
    int my=GetMouseY();
    bool insideX=mx>=x && mx<x+w;
    bool insideY=my>=y && my<y+h;
    return insideX && insideY && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool button(string label,int x,int y,int w){
    DrawRectangle(x,y,w,44,DARKBLUE);
    int width=MeasureText(label.c_str(),20);
    DrawText(label.c_str(),x+(w-width)/2,y+12,20,WHITE);
    return clicked(x,y,w,44);
}

// Start a new form when a flight is opened.
void openFlight(int i){
    flight=i;
    seat=-1;
    name="";
    msg="";
    screen=2;
}

void flights(){
    DrawText("Flights from Islamabad",40,99,32,DARKBLUE);
    DrawText("ONE WAY",824,106,20,DARKGRAY);
    DrawText("FLIGHT",62,164,16,GRAY);
    DrawText("DESTINATION",200,164,16,GRAY);
    DrawText("DEPARTS",435,164,16,GRAY);
    DrawText("FARE PER SEAT",595,164,16,GRAY);
    for(int i=0;i<4;i++){
        int y=194+i*94;
        DrawRectangle(40,y,900,78,WHITE);
        DrawRectangle(40,y,6,78,SKYBLUE);
        DrawText(code[i].c_str(),62,y+27,22,DARKBLUE);
        DrawText(city[i].c_str(),200,y+25,26,BLACK);
        DrawText(depart[i].c_str(),435,y+27,22,DARKGRAY);
        DrawText(TextFormat("PKR %d",fare[i]),595,y+27,22,DARKGRAY);
        if(button("Open",790,y+17,125)) openFlight(i);
    }
}

int main(){
    InitWindow(980,620,"SkyDesk - Flight booking");
    SetTargetFPS(60);
    load();
    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(0,0,980,70,DARKBLUE);
        DrawText("SkyDesk",40,18,34,WHITE);
        DrawText("ISB   /   PAKISTAN",725,25,20,WHITE);
        DrawRectangle(40,66,139,4,GOLD);
        if(screen==1) flights();
        else if(screen==2){
            seats();
            if(screen==2) booking();
        }
        else ticket();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

// PART 2 - Hajra Asif | Seat map and Auto Seat
// PART 2 - Hajra Asif | Seat map and Auto Seat
string seatName(int n){
    string letters="ABCDEF";
    int row=n/6+1;
    int col=n%6;
    return to_string(row)+letters[col];
}

// Search from 1A to 6F. Stop at the first free seat.
void autoSeat(){
    seat=-1;
    for(int i=0;i<36;i++){
        if(owner[flight][i]==""){
            seat=i;
            msg="";
            return;
        }
    }
    msg="Flight full. Try another flight.";
}

// Draw one seat and check if the user clicked it.
void drawSeat(int i){
    int x=65+(i%6)*65;
    int y=233+(i/6)*46;
    if(i%6>=3) x+=24;
    DrawRectangle(x,y,54,36,SKYBLUE);
    if(owner[flight][i]!="") DrawRectangle(x,y,54,36,GOLD);
    if(i==seat) DrawRectangle(x,y,54,36,LIME);
    DrawText(seatName(i).c_str(),x+15,y+9,18,BLACK);
    if(clicked(x,y,54,36)){
        seat=i;
        msg="";
        // A gold seat opens its saved ticket.
        if(owner[flight][i]!="") screen=3;
    }
}

void seats(){
    DrawText(city[flight].c_str(),40,100,32,DARKBLUE);
    DrawText(code[flight].c_str(),238,107,21,DARKGRAY);
    DrawText(depart[flight].c_str(),333,107,21,DARKGRAY);
    DrawRectangle(40,158,455,415,WHITE);
    DrawText("Choose a seat",65,182,24,BLACK);
    if(button("Auto Seat",330,172,140)) autoSeat();

    // Each row has six seats. Leave an aisle after column C.
    for(int i=0;i<36;i++){
        drawSeat(i);
    }
    DrawRectangle(65,530,15,15,SKYBLUE);
    DrawText("Free",87,528,18,DARKGRAY);
    DrawRectangle(168,530,15,15,LIME);
    DrawText("Selected",190,528,18,DARKGRAY);
    DrawRectangle(307,530,15,15,GOLD);
    DrawText("View ticket",329,528,18,DARKGRAY);
    if(button("All flights",790,94,150)) screen=1;
}

// PART 3A - Aroosh Aamir | Passenger, fare and booking file
// Each line contains flight index, seat index and passenger name.
// A dash in place of the name cancels that booking.
void load(){
    ifstream file("skydesk_simple.txt");
    int f,s;
    string person;
    while(file>>f>>s){
        file.ignore(); // Skip the space before the name.
        getline(file,person);
        if(f>=0 && f<4 && s>=0 && s<36){
            if(person=="-") person="";
            owner[f][s]=person;
        }
    }
}

bool save(string person){
    ofstream file("skydesk_simple.txt",ios::app);
    file<<flight<<" "<<seat<<" "<<person<<"\n";
    file.close();
    if(!file){
        msg="Could not save. Check folder.";
        return false;
    }
    return true;
}
// Let the passenger type a name or press Backspace.
void readName(){
    int key=GetCharPressed();
    while(key!=0){
        bool capital=key>='A' && key<='Z';
        bool small=key>='a' && key<='z';
        if(name.size()<16){
            if(capital || small) name+=char(key);
            else if(key==' ' && name!=""){
                if(name.back()!=' ') name+=" ";
            }
        }
        key=GetCharPressed();
    }
    if(IsKeyPressed(KEY_BACKSPACE) && name!="") name.pop_back();
}

// Save only when both the name and the seat are ready.
void confirmBooking(){
    if(name=="") msg="Enter your name first.";
    else if(seat==-1) msg="Choose a seat first.";
    else if(save(name)){
        owner[flight][seat]=name;
        msg="";
        screen=3;
    }
}

void booking(){
    DrawRectangle(520,158,420,415,WHITE);
    DrawText("Passenger name",550,185,24,BLACK);
    DrawText("Type up to 16 letters and spaces",550,221,17,DARKGRAY);
    readName();
    DrawRectangle(550,252,360,52,RAYWHITE);
    DrawText((name+"_").c_str(),564,267,21,DARKBLUE);
    DrawText("Seat",550,335,20,DARKGRAY);
    if(seat==-1) DrawText("Choose one",738,335,20,DARKGRAY);
    else DrawText(seatName(seat).c_str(),738,335,20,DARKBLUE);
    DrawText("Fare",550,382,20,DARKGRAY);
    DrawText(TextFormat("PKR %d",fare[flight]),738,382,22,DARKBLUE);
    DrawText(msg.c_str(),550,444,18,MAROON);

    if(button("Confirm booking",550,499,360)) confirmBooking();
}

// PART 3B - Somia Iqbal | Ticket and cancellation
void drawTicket(){
    // Read the details of the selected flight and seat.
    DrawRectangle(90,115,800,345,WHITE);
    DrawRectangle(90,115,800,8,GOLD);
    DrawText("BOARDING PASS",128,151,20,DARKBLUE);
    DrawText("DEMO ONLY",707,151,18,DARKGRAY);
    DrawText("Islamabad",128,201,34,BLACK);
    DrawText("to",388,209,24,GRAY);
    DrawText(city[flight].c_str(),467,201,34,DARKBLUE);
    DrawLine(128,263,852,263,LIGHTGRAY);
    DrawText("PASSENGER",128,290,16,GRAY);
    DrawText(owner[flight][seat].c_str(),128,319,22,BLACK);
    DrawText("FLIGHT",544,290,16,GRAY);
    DrawText(code[flight].c_str(),544,319,22,BLACK);
    DrawText("SEAT",741,290,16,GRAY);
    DrawText(seatName(seat).c_str(),741,319,22,DARKBLUE);
    DrawText("DEPARTURE",128,388,16,GRAY);
    DrawText(depart[flight].c_str(),269,385,21,BLACK);
    DrawText(TextFormat("PKR %d",fare[flight]),544,385,22,DARKBLUE);
}

void cancelTicket(){
    // Change the seat only when the file was saved.
    if(save("-")){
        owner[flight][seat]="";
        seat=-1;
        screen=2;
        msg="Cancelled. Seat released.";
    }
    asking=false;
}

void ticket(){
    drawTicket();
    // The first click only asks for confirmation.
    if(!asking){
        if(button("Back to seats",90,504,225)){
            seat=-1;
            msg="";
            screen=2;
        }
        if(button("Cancel ticket",665,504,225)) asking=true;
    }
    else{
        DrawText("Release this seat?",90,516,22,MAROON);
        if(button("Keep",487,504,160)) asking=false;
        if(button("Yes, cancel",665,504,225)) cancelTicket();
    }
    DrawText(msg.c_str(),90,572,18,MAROON);
}
