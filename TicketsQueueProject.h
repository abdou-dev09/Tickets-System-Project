#include "clsDate.h"
#include <queue>
#include <string>
#include <iomanip>
#include <iostream>
#include <stack>
class clsQueueLine {
private:
  class _Ticket {
  public:
    string TicketNumber;
    string Date, Time;
    short _clientstoserve;
    int _TimeToServe ;
  };
  string _Prefix;
  int _DurationToService = 0;
  short _TotalTickets = 0;
  short _ServedClients = 0;
  short _WaitingClients = 0;

  std::queue<_Ticket> Tickets;
  void PrintTicketInfo(_Ticket ticket) const {
    cout << "\n\t\t___________________________\n";
    cout << "\n\t\t\t    " << ticket.TicketNumber;
    cout << "\n\n\t\t    " << ticket.Date << "  -  " << ticket.Time;
    cout << "\n\t\t    Wating Clients = " << ticket._clientstoserve;
    cout << "\n\t\t      Serve Time In";
    cout << "\n\t\t       " << ticket._TimeToServe << " Minutes.";
    cout << "\n\t\t___________________________\n\n";
  }

public:
  clsQueueLine(string Prefix, int DurationToService) {
    _Prefix = Prefix;
    _DurationToService = DurationToService;
  }
  void IssueTicket() {
    _TotalTickets++;
    int TicketNumber = _TotalTickets;
    _Ticket ticket;
    ticket.Date = clsDate::GetSystemDate().DateToString();
    ticket.Time = clsDate::StringClockTime();
    ticket._clientstoserve = static_cast<short>(Tickets.size());
    ticket._TimeToServe = ticket._clientstoserve * _DurationToService;
    ticket.TicketNumber = _Prefix + (_TotalTickets < 10 ? "0" + to_string(TicketNumber):to_string(TicketNumber));
    _WaitingClients++;
    
    Tickets.push(ticket);
    
  }
  void ServeNextClient(){
    std::queue<_Ticket> UpdatedQueue;
    if (!Tickets.empty()) {
      Tickets.pop();
      _ServedClients++;
      _WaitingClients--;
    short ahead = 0;
    while (!Tickets.empty()) {
    _Ticket ticket = Tickets.front();
    ticket._clientstoserve = ahead;
    ticket._TimeToServe = ahead * _DurationToService;
    UpdatedQueue.push(ticket);
    Tickets.pop();
    ahead++;
  }
  Tickets = UpdatedQueue;
}   
  }
  void PrintInfo() {
    const int width = 34;
    cout << string(width, '-') << "\n";
    cout << setw((width + 10) / 2) << "Queue Info" << "\n";
    cout << string(width, '-') << "\n\n";

    cout << "  " << left << setw(16) << "Prefix" << "= " << _Prefix << "\n";
    cout << "  " << left << setw(16) << "Total Tickets" << "= " << _TotalTickets
         << "\n";
    cout << "  " << left << setw(16) << "Served Clients" << "= "
         << _ServedClients << "\n";
    cout << "  " << left << setw(16) << "Waiting Clients" << "= "
         << _WaitingClients << "\n\n";
    cout << string(width, '-') << "\n";
  }
  void PrintTicketsLineRTL() {
    if (Tickets.empty()) {
      return;
    }
    std::queue<_Ticket> TempQueue = Tickets;
    cout << "Tickets:  ";
    while (TempQueue.size() != 1) {
      cout << TempQueue.front().TicketNumber << " <--  ";
      TempQueue.pop();
    }

    cout << TempQueue.front().TicketNumber << "  ";
  }
  void PrintTicketsLineLTR() {
    if (Tickets.empty()) {
      return;
    }
    std::queue<_Ticket> TempQueue = Tickets;
    std::stack<_Ticket> TicketsStack;
    while (!TempQueue.empty()) {
      TicketsStack.push(TempQueue.front());
      TempQueue.pop();
    }
    cout << "Tickets:  ";
    while (TicketsStack.size() != 1) {
      cout << TicketsStack.top().TicketNumber << " -->  ";
      TicketsStack.pop();
    }
    cout << TicketsStack.top().TicketNumber << "  ";
  }
  void PrintAllTickets() {
    if (Tickets.size() == 0) {
      cout << "No Tickets.\n";
      return;
    } 
    std::queue<_Ticket> TempQueue = Tickets;
    while (!TempQueue.empty()) {
      PrintTicketInfo(TempQueue.front());
      TempQueue.pop();
    }
  }
};