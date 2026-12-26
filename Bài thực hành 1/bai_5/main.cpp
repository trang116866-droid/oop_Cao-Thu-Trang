#include<bits/stdc++.h>
using namespace std;

class Vehicle{
protected:
	int vehicleID;
	int entryTime;
	int parkingDuration;
	double parkingFee;
	bool isOccupied;

	double calcFee(double baseRate) const{
		int dur = parkingDuration;
		double fee = 0.0;
		if((entryTime>=6 && entryTime<10) || (entryTime>=15 && entryTime<19)){
			if(dur>0 && dur<=2){
				fee = (baseRate + 0.3*baseRate) * dur;
			}else{
				dur -= 2;
				fee = (baseRate + 0.3*baseRate)*2 + ((baseRate + 0.3*baseRate) - (baseRate*0.3*0.1))*dur;
			}
		}else{
			if(dur>0 && dur<=2){
				fee = (baseRate - 0.05*baseRate) * dur;
			}else{
				dur -= 2;
				fee = (baseRate - 0.05*baseRate)*2 + ((baseRate - 0.05*baseRate)*0.9)*dur;
			}
		}
		return fee;
	}

public:
	Vehicle(){
		vehicleID=0;
		parkingDuration=0;
		entryTime=0;
		parkingFee=0;
		isOccupied=false;
	}
	Vehicle(int ID, int Time, int Duration){
		if(Time<0 || Time>23) throw invalid_argument("Gio vao bai khong hop le!");
		if(Duration<1 || Duration>23) throw invalid_argument("Gio do khong hop le!");
		vehicleID=ID;
		entryTime=Time;
		parkingDuration=Duration;
		parkingFee=0;
		isOccupied=true;
	}
	virtual ~Vehicle() = default;

	int getVehicleID() const{ return vehicleID; }
	int getEntryTime() const{ return entryTime; }
	int getParkingDuration() const{ return parkingDuration; }
	double getParkingFee() const{ return parkingFee; }

	void setvehicleID(int ID){
		if(ID<0) throw invalid_argument("Ma dinh danh khong hop le!");
		vehicleID = ID;
	}
	void setentryTime(int Time){
		if(Time<0 || Time>23) throw invalid_argument("Gio vao bai khong hop le!");
		entryTime=Time;
	}
	void setparkingDuration(int Duration){
		if(Duration<1 || Duration>23) throw invalid_argument("Gio do khong hop le!");
		parkingDuration=Duration;
	}
	void setparkingFee(double Fee){
		if(Fee<0) throw invalid_argument("Phi do xe khong hop le!");
		parkingFee=Fee;
	}

	virtual double calculateFee() = 0;
	virtual void display() const = 0;
	virtual string getType() const = 0;
	virtual string toFileFormat() const = 0;
};

class Car final : public Vehicle{
private:
	int numberOfSeats;
public:
	Car(int ID, int Time, int Duration, int seats)
		: Vehicle(ID, Time, Duration), numberOfSeats(seats){
		calculateFee();
	}
	double calculateFee() override{
		parkingFee = calcFee(6.0);
		return parkingFee;
	}
	void display() const override{
		cout<<vehicleID<<endl<<getType()<<endl<<entryTime<<endl<<parkingDuration<<endl<<numberOfSeats<<endl<<parkingFee<<endl;
	}
	string getType() const override{ return "Car"; }
	string toFileFormat() const override{
		return "CAR " + to_string(vehicleID) + " " + to_string(entryTime) + " " + to_string(parkingDuration) + " " + to_string(numberOfSeats);
	}
};

class Motorcycle final : public Vehicle{
private:
	int engineCapacity;
public:
	Motorcycle(int ID, int Time, int Duration, int cc)
		: Vehicle(ID, Time, Duration), engineCapacity(cc){
		calculateFee();
	}
	double calculateFee() override{
		parkingFee = calcFee(4.0);
		return parkingFee;
	}
	void display() const override{
		cout<<vehicleID<<endl<<getType()<<endl<<entryTime<<endl<<parkingDuration<<endl<<engineCapacity<<endl<<parkingFee<<endl;
	}
	string getType() const override{ return "Motorcycle"; }
	string toFileFormat() const override{
		return "MOTORCYCLE " + to_string(vehicleID) + " " + to_string(entryTime) + " " + to_string(parkingDuration) + " " + to_string(engineCapacity);
	}
};

class Bicycle final : public Vehicle{
private:
	bool isElectric;
public:
	Bicycle(int ID, int Time, int Duration, bool electric)
		: Vehicle(ID, Time, Duration), isElectric(electric){
		calculateFee();
	}
	double calculateFee() override{
		parkingFee = calcFee(2.0);
		return parkingFee;
	}
	void display() const override{
		cout<<vehicleID<<endl<<getType()<<endl<<entryTime<<endl<<parkingDuration<<endl<<(isElectric?"Electric":"Normal")<<endl<<parkingFee<<endl;
	}
	string getType() const override{ return "Bicycle"; }
	string toFileFormat() const override{
		return "BICYCLE " + to_string(vehicleID) + " " + to_string(entryTime) + " " + to_string(parkingDuration) + " " + (isElectric?"1":"0");
	}
};

class ParkingLot{
	int parkID;
	char size;
	int capacity;
	vector<unique_ptr<Vehicle>> vehicles;
public:
	ParkingLot(int pID, char pSize){
		parkID=pID;
		size=pSize;
		if(size=='S' || size=='s') capacity=1;
		else if(size=='M' || size=='m') capacity=2;
		else if(size=='L' || size=='l') capacity=3;
		else throw invalid_argument("Kich thuoc bai do khong hop le!");
	}
	int getParkID() const{ return parkID; }
	int getCurrentVehicleCount() const{ return (int)vehicles.size(); }
	char getSize() const{ return size; }
	bool isFull() const{ return (int)vehicles.size() >= capacity; }
	const vector<unique_ptr<Vehicle>>& getVehicles() const{ return vehicles; }

	bool addVehicle(unique_ptr<Vehicle> v){
		if(!v || isFull()) return false;
		v->calculateFee();
		vehicles.push_back(move(v));
		return true;
	}
	int findVehicle(int vID) const{
		for(int i=0;i<(int)vehicles.size();i++){
			if(vehicles[i] && vehicles[i]->getVehicleID()==vID) return i;
		}
		return -1;
	}
	bool removeVehicle(int vID){
		int k=findVehicle(vID);
		if(k==-1) return false;
		vehicles.erase(vehicles.begin()+k);
		return true;
	}
	void displayLotInfor() const{
		cout<<parkID<<" "<<size<<" "<<vehicles.size()<<endl;
	}
	void InformationVehicle() const{
		for(const auto& v : vehicles) if(v) v->display();
	}
	void listVehicleType(const string& type) const{
		bool timkiem=false;
		for(const auto& v : vehicles){
			if(v && v->getType()==type){ v->display(); timkiem=true; }
		}
		if(!timkiem) cout<<"Khong tim thay xe"<<endl;
	}
	void averageFee() const{
		double phitbCar=0, phitbBicycle=0, phitbMotorcycle=0;
		int c=0, m=0, b=0;
		for(const auto& v : vehicles){
			if(!v) continue;
			string t = v->getType();
			if(t=="Car"){ phitbCar+=v->calculateFee(); c++; }
			else if(t=="Bicycle"){ phitbBicycle+=v->calculateFee(); b++; }
			else if(t=="Motorcycle"){ phitbMotorcycle+=v->calculateFee(); m++; }
		}
		if(c>0) cout<<"Phi trung binh xe Car:"<<phitbCar/c<<endl; else cout<<"Khong co xe Car"<<endl;
		if(b>0) cout<<"Phi trung binh xe Bicycle:"<<phitbBicycle/b<<endl; else cout<<"Khong co xe Bicycle"<<endl;
		if(m>0) cout<<"Phi trung binh xe Motorcycle:"<<phitbMotorcycle/m<<endl; else cout<<"Khong co xe Motorcycle"<<endl;
	}
};

class SystemInterface{
private:
	vector<ParkingLot> parkingLots;
public:
	void loadFromFile(const string& filename){
		ifstream ifs(filename);
		if(!ifs.is_open()) throw runtime_error("Khong mo duoc tep ParkingLotInfo.txt!");
		vector<ParkingLot> loaded;
		string line;
		while(getline(ifs, line)){
			if(line.empty()) continue;
			istringstream iss(line);
			string tag; iss >> tag;
			if(tag=="PARKING_LOT"){
				int id; char sz;
				if(!(iss>>id>>sz)) throw runtime_error("Sai dinh dang PARKING_LOT!");
				loaded.emplace_back(id, sz);
			}else if(tag=="CAR" || tag=="MOTORCYCLE" || tag=="BICYCLE"){
				if(loaded.empty()) throw runtime_error("Thieu PARKING_LOT truoc xe!");
				int id, entry, dur, extra;
				if(!(iss>>id>>entry>>dur>>extra)) throw runtime_error("Sai dinh dang xe!");
				unique_ptr<Vehicle> v;
				if(tag=="CAR") v = make_unique<Car>(id, entry, dur, extra);
				else if(tag=="MOTORCYCLE") v = make_unique<Motorcycle>(id, entry, dur, extra);
				else v = make_unique<Bicycle>(id, entry, dur, extra!=0);
				if(!loaded.back().addVehicle(move(v))) throw runtime_error("Bai do day khi nap tep!");
			}else{
				throw runtime_error("Tu khoa khong hop le trong tep!");
			}
		}
		parkingLots = move(loaded);
	}

	void saveToFile(const string& filename) const{
		ofstream ofs(filename);
		if(!ofs.is_open()) throw runtime_error("Khong mo duoc tep ParkingLotInfo.txt!");
		for(const auto& lot : parkingLots){
			ofs<<"PARKING_LOT "<<lot.getParkID()<<" "<<lot.getSize()<<"\n";
			for(const auto& v : lot.getVehicles()){
				if(v) ofs<<v->toFileFormat()<<"\n";
			}
		}
	}

	bool addLot(){
		int pID; char pSize;
		cout<<"Nhap ma bai do: "; cin>>pID;
		cout<<"Nhap kich thuoc bai do (S/M/L): "; cin>>pSize;
		parkingLots.emplace_back(pID, pSize);
		return true;
	}
	bool removeLot(int pID){
		for(auto it=parkingLots.begin(); it!=parkingLots.end(); ++it){
			if(it->getParkID()==pID){
				parkingLots.erase(it);
				cout<<"Xoa bai do thanh cong!\n";
				return true;
			}
		}
		cout<<"Khong tim thay bai do!\n";
		return false;
	}
	bool AddVehicle(){
		if(parkingLots.empty()){ cout<<"Chua co bai do xe\n"; return false; }
		int vID,entryTime,parkingDuration,typeChoice;
		cout<<"Nhap ma xe:"; cin>>vID;
		for(const auto& lot : parkingLots){
			if(lot.findVehicle(vID)!=-1){ cout<<"Ma xe da ton tai!\n"; return false; }
		}
		cout<<"Chon loai xe (1.Car, 2.Motorcycle, 3.Bicycle):"; cin>>typeChoice;
		cout<<"Nhap thoi gian vao bai:"; cin>>entryTime;
		if(entryTime<0 || entryTime>23) throw invalid_argument("Gio vao bai khong hop le!");
		cout<<"Nhap thoi gian do xe:"; cin>>parkingDuration;

		unique_ptr<Vehicle> v;
		if(typeChoice==1){ int seats; cout<<"Nhap so cho ngoi:"; cin>>seats; v = make_unique<Car>(vID, entryTime, parkingDuration, seats); }
		else if(typeChoice==2){ int cc; cout<<"Nhap dung tich cc:"; cin>>cc; v = make_unique<Motorcycle>(vID, entryTime, parkingDuration, cc); }
		else if(typeChoice==3){ int elec; cout<<"Xe dap dien? (1:Co, 0:Khong):"; cin>>elec; v = make_unique<Bicycle>(vID, entryTime, parkingDuration, elec!=0); }
		else throw invalid_argument("Loai xe khong hop le!");

		for(auto& lot : parkingLots){
			if(!lot.isFull()){
				int lotID = lot.getParkID();
				lot.addVehicle(move(v));
				cout<<"Them xe thanh cong! Ma bai do:"<<lotID<<endl;
				return true;
			}
		}
		cout<<"Tat ca bai do da day!\n";
		return false;
	}
	bool RemoveVehicle(int vID){
		for(auto& lot : parkingLots){
			if(lot.removeVehicle(vID)){ cout<<"Lay xe ra thanh cong!\n"; return true; }
		}
		cout<<"Khong tim thay xe!\n";
		return false;
	}
	void listVehicletype(const string& type) const{
		for(const auto& lot : parkingLots) lot.listVehicleType(type);
	}
	void informationVehicle(int parkID) const{
		for(const auto& lot : parkingLots){
			if(lot.getParkID()==parkID){ lot.InformationVehicle(); return; }
		}
	}
	void DisplayLotInfor() const{
		for(const auto& lot : parkingLots){ lot.displayLotInfor(); lot.InformationVehicle(); }
	}
	void AverageFee() const{
		for(const auto& lot : parkingLots){
			cout<<"Bai xe:"<<lot.getParkID()<<endl;
			lot.averageFee();
		}
	}
	void runMenu();
};

void SystemInterface::runMenu(){
	const string filename = "ParkingLotInfo.txt";
	try{ loadFromFile(filename); }
	catch(const exception& e){ cout<<"[LOI HE THONG]: "<<e.what()<<"\n"; }

	int chon=0;
	while(chon!=10){
		cout<<"\n=====Quan ly bai do xe====\n1.Tao bai do\n2.Them xe\n3.Xoa bai do\n4.Lay xe ra\n5.Hien thi tat ca bai do\n6.Hien thi xe theo bai\n7.Liet ke xe theo loai\n8.Bao cao phi trung binh\n9.Doc du lieu tu tep\n10.Xuat tep & Thoat\nChon:";
		try{
			if(!(cin>>chon)){ cin.clear(); cin.ignore(10000,'\n'); throw invalid_argument("Lua chon khong hop le!"); }
			if(chon==1) addLot();
			else if(chon==2) 
        AddVehicle();
			else if(chon==3)
      { 
        int pID; 
        cout<<"Nhap ma so bai do can xoa:"; 
        cin>>pID; 
        removeLot(pID); 
      }
			else if(chon==4)
      { 
        int vID; 
        cout<<"Nhap ma xe:"; 
        cin>>vID; 
        RemoveVehicle(vID); 
      }
			else if(chon==5) 
        DisplayLotInfor();
			else if(chon==6)
      { 
        int parkID; 
        cout<<"Nhap ma bai do:"; 
        cin>>parkID; 
        informationVehicle(parkID); 
      }
			else if(chon==7)
      { 
        string type; 
        cout<<"Nhap loai xe(Motorcycle/Car/Bicycle):"; 
        cin>>type; 
        listVehicletype(type); 
      }
			else if(chon==8) 
        AverageFee();
			else if(chon==9)
      { 
        loadFromFile(filename); 
        cout<<"Doc tep thanh cong!\n"; 
      }
			else if(chon==10)
      { 
        saveToFile(filename); 
        cout<<"Da luu va thoat chuong trinh\n"; 
      }
			else cout<<"Lua chon khong hop le!";
		}catch(const exception& e){
			cout<<"[LOI HE THONG]: "<<e.what()<<"\n";
		}
	}
}

int main(){
	SystemInterface s;
	s.runMenu();
	return 0;
}
