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
		vehicleID=ID;
		entryTime=Time;
		parkingDuration=Duration;
		parkingFee=0;
		isOccupied=true;
	}
	virtual ~Vehicle(){}

	int getVehicleID() const{ return vehicleID; }
	int getEntryTime() const{ return entryTime; }
	int getParkingDuration() const{ return parkingDuration; }
	double getParkingFee() const{ return parkingFee; }

	void setvehicleID(int ID){
		if(ID<0){ cout<<"Ma dinh danh khong hop le\n"; return; }
		vehicleID = ID;
	}
	void setentryTime(int Time){
		if(Time<0 || Time>23) cout<<"Gio vao bai khong hop le\n";
		else entryTime=Time;
	}
	void setparkingDuration(int Duration){
		if(Duration<1 || Duration>23) cout<<"Gio do khong hop le\n";
		else parkingDuration=Duration;
	}
	void setparkingFee(double Fee){
		if(Fee<0) cout<<"Phi do xe khong hop le\n";
		else parkingFee=Fee;
	}

	virtual Vehicle* clone() const = 0;
	virtual double calculateFee() = 0;
	virtual void display() const = 0;
	virtual string getType() const = 0;
};

class Car final : public Vehicle{
private:
	int numberOfSeats;
public:
	Car(int ID, int Time, int Duration, int seats)
		: Vehicle(ID, Time, Duration), numberOfSeats(seats){
		calculateFee();
	}
	Vehicle* clone() const override{ return new Car(*this); }
	double calculateFee() override{
		parkingFee = calcFee(6.0);
		return parkingFee;
	}
	void display() const override{
		cout<<vehicleID<<endl<<getType()<<endl<<entryTime<<endl<<parkingDuration<<endl<<numberOfSeats<<endl<<parkingFee<<endl;
	}
	string getType() const override{ return "Car"; }
};

class Motorcycle final : public Vehicle{
private:
	int engineCapacity;
public:
	Motorcycle(int ID, int Time, int Duration, int cc)
		: Vehicle(ID, Time, Duration), engineCapacity(cc){
		calculateFee();
	}
	Vehicle* clone() const override{ return new Motorcycle(*this); }
	double calculateFee() override{
		parkingFee = calcFee(4.0);
		return parkingFee;
	}
	void display() const override{
		cout<<vehicleID<<endl<<getType()<<endl<<entryTime<<endl<<parkingDuration<<endl<<engineCapacity<<endl<<parkingFee<<endl;
	}
	string getType() const override{ return "Motorcycle"; }
};

class Bicycle final : public Vehicle{
private:
	bool isElectric;
public:
	Bicycle(int ID, int Time, int Duration, bool electric)
		: Vehicle(ID, Time, Duration), isElectric(electric){
		calculateFee();
	}
	Vehicle* clone() const override{ return new Bicycle(*this); }
	double calculateFee() override{
		parkingFee = calcFee(2.0);
		return parkingFee;
	}
	void display() const override{
		cout<<vehicleID<<endl<<getType()<<endl<<entryTime<<endl<<parkingDuration<<endl<<(isElectric?"Electric":"Normal")<<endl<<parkingFee<<endl;
	}
	string getType() const override{ return "Bicycle"; }
};

class ParkingLot{
	int parkID;
	char size;
	int capacity;
	int currentVehicleCount;
	Vehicle** vehicles;
public:
	ParkingLot(){
		parkID=0;
		size=' ';
		capacity=1;
		currentVehicleCount=0;
		vehicles = new Vehicle*[capacity];
		for(int i=0;i<capacity;i++) vehicles[i]=nullptr;
	}
	ParkingLot(int pID,char pSize){
		parkID=pID;
		size=pSize;
		currentVehicleCount=0;
		if(size=='S' || size=='s') capacity=1;
		else if(size=='M' || size=='m') capacity=2;
		else if(size=='L' || size=='l') capacity=3;
		else capacity=1;
		vehicles = new Vehicle*[capacity];
		for(int i=0;i<capacity;i++) vehicles[i]=nullptr;
	}
	~ParkingLot(){
		for (int i = 0; i < currentVehicleCount; i++) {
			delete vehicles[i];
			vehicles[i] = nullptr;
		}
		delete[] vehicles;
		vehicles = nullptr;
	}
	ParkingLot(const ParkingLot& other){
		parkID = other.parkID;
		size = other.size;
		capacity = other.capacity;
		currentVehicleCount = other.currentVehicleCount;
		vehicles = new Vehicle*[capacity];
		for (int i = 0; i < capacity; i++) vehicles[i] = nullptr;
		for (int i = 0; i < currentVehicleCount; i++) {
			if (other.vehicles[i] != nullptr) vehicles[i] = other.vehicles[i]->clone();
		}
	}
	ParkingLot& operator=(const ParkingLot& other){
		if (this == &other) return *this;
		for (int i = 0; i < currentVehicleCount; i++) {
			delete vehicles[i];
			vehicles[i] = nullptr;
		}
		delete[] vehicles;
		parkID = other.parkID;
		size = other.size;
		capacity = other.capacity;
		currentVehicleCount = other.currentVehicleCount;
		vehicles = new Vehicle*[capacity];
		for (int i = 0; i < capacity; i++) vehicles[i] = nullptr;
		for (int i = 0; i < currentVehicleCount; i++) {
			if (other.vehicles[i] != nullptr) vehicles[i] = other.vehicles[i]->clone();
		}
		return *this;
	}
	int getParkID(){ return parkID; }
	int getCurrentVehicleCount() const{ return currentVehicleCount; }
	char getSize(){ return size; }
	bool isFull() const{
		if(size=='S' || size=='s') return currentVehicleCount>=1;
		if(size=='M' || size=='m') return currentVehicleCount>=2;
		if(size=='L' || size=='l') return currentVehicleCount>=3;
		return true;
	}
	void resize(int newCapacity){
		Vehicle** newArr = new Vehicle*[newCapacity];
		for (int i = 0; i < newCapacity; i++) newArr[i] = nullptr;
		for (int i = 0; i < currentVehicleCount; i++) newArr[i] = vehicles[i];
		delete[] vehicles;
		vehicles = newArr;
		capacity = newCapacity;
	}
	bool addVehicle(Vehicle* v){
		if(v == nullptr) return false;
		if (currentVehicleCount == capacity) resize(capacity * 2);
		v->calculateFee();
		vehicles[currentVehicleCount] = v;
		currentVehicleCount++;
		return true;
	}
	int findVehicle(int vID) const{
		for(int i=0;i<currentVehicleCount;i++){
			if(vehicles[i]!=nullptr && vehicles[i]->getVehicleID()==vID) return i;
		}
		return -1;
	}
	bool removeVehicle(int vID){
		int k=findVehicle(vID);
		if(k==-1) return false;
		delete vehicles[k];
		for(int i=k;i<currentVehicleCount-1;i++) vehicles[i]=vehicles[i+1];
		currentVehicleCount--;
		vehicles[currentVehicleCount]=nullptr;
		return true;
	}
	void displayLotInfor(){
		cout<<parkID<<" "<<size<<" "<<currentVehicleCount<<endl;
	}
	void InformationVehicle(){
		for(int i=0;i<currentVehicleCount;i++){
			if(vehicles[i]!=nullptr) vehicles[i]->display();
		}
	}
	void listVehicleType(string type){
		bool timkiem=false;
		for(int i=0;i<currentVehicleCount;i++){
			if(vehicles[i]!=nullptr && vehicles[i]->getType()==type){
				vehicles[i]->display();
				timkiem=true;
			}
		}
		if(!timkiem) cout<<"Khong tim thay xe"<<endl;
	}
	void averageFee(){
		double phitbCar=0, phitbBicycle=0, phitbMotorcycle=0;
		int c=0, m=0, b=0;
		for(int i=0;i<currentVehicleCount;i++){
			if(vehicles[i]==nullptr) continue;
			string t = vehicles[i]->getType();
			if(t=="Car"){ phitbCar+=vehicles[i]->calculateFee(); c++; }
			else if(t=="Bicycle"){ phitbBicycle+=vehicles[i]->calculateFee(); b++; }
			else if(t=="Motorcycle"){ phitbMotorcycle+=vehicles[i]->calculateFee(); m++; }
		}
		if(c>0) cout<<"Phi trung binh xe Car:"<<phitbCar/c<<endl; else cout<<"Khong co xe Car"<<endl;
		if(b>0) cout<<"Phi trung binh xe Bicycle:"<<phitbBicycle/b<<endl; else cout<<"Khong co xe Bicycle"<<endl;
		if(m>0) cout<<"Phi trung binh xe Motorcycle:"<<phitbMotorcycle/m<<endl; else cout<<"Khong co xe Motorcycle"<<endl;
	}
};

class SystemInterface{
private:
	int lotCapacity;
	int currentLotCount;
	ParkingLot** parkingLots;
	void clearLots() {
		if (parkingLots != nullptr) {
			for (int i = 0; i < currentLotCount; i++) {
				delete parkingLots[i];
				parkingLots[i] = nullptr;
			}
			delete[] parkingLots;
			parkingLots = nullptr;
		}
		currentLotCount = 0;
	}
public:
	SystemInterface(){
		lotCapacity=5;
		currentLotCount=0;
		parkingLots=new ParkingLot*[lotCapacity];
		for(int i=0;i<lotCapacity;i++) parkingLots[i]=nullptr;
	}
	~SystemInterface() { clearLots(); }
	SystemInterface(const SystemInterface& other) {
		lotCapacity = other.lotCapacity;
		currentLotCount = other.currentLotCount;
		parkingLots = new ParkingLot*[lotCapacity];
		for (int i = 0; i < lotCapacity; i++) parkingLots[i] = nullptr;
		for (int i = 0; i < currentLotCount; i++) {
			if (other.parkingLots[i] != nullptr) parkingLots[i] = new ParkingLot(*other.parkingLots[i]);
		}
	}
	SystemInterface& operator=(const SystemInterface& other) {
		if (this == &other) return *this;
		clearLots();
		lotCapacity = other.lotCapacity;
		currentLotCount = other.currentLotCount;
		parkingLots = new ParkingLot*[lotCapacity];
		for (int i = 0; i < lotCapacity; i++) parkingLots[i] = nullptr;
		for (int i = 0; i < currentLotCount; i++) {
			if (other.parkingLots[i] != nullptr) parkingLots[i] = new ParkingLot(*other.parkingLots[i]);
		}
		return *this;
	}
	void resizeSystem(int newCapacity) {
		if (newCapacity <= lotCapacity) return;
		ParkingLot** newLots = new ParkingLot*[newCapacity];
		for (int i = 0; i < newCapacity; i++) newLots[i] = nullptr;
		for (int i = 0; i < currentLotCount; i++) newLots[i] = parkingLots[i];
		delete[] parkingLots;
		parkingLots = newLots;
		lotCapacity = newCapacity;
	}
	bool addLot() {
		if (currentLotCount == lotCapacity) resizeSystem(lotCapacity * 2);
		int pID;
		char pSize;
		cout << "Nhap ma bai do: "; cin >> pID;
		cout << "Nhap kich thuoc bai do (S/M/L): "; cin >> pSize;
		parkingLots[currentLotCount] = new ParkingLot(pID, pSize);
		currentLotCount++;
		return true;
	}
	bool removeLot(int pID) {
		int k = -1;
		for (int i = 0; i < currentLotCount; i++) {
			if (parkingLots[i] != nullptr && parkingLots[i]->getParkID() == pID) { k = i; break; }
		}
		if (k == -1) { cout << "Khong tim thay bai do!\n"; return false; }
		delete parkingLots[k];
		for (int i = k; i < currentLotCount - 1; i++) parkingLots[i] = parkingLots[i + 1];
		currentLotCount--;
		parkingLots[currentLotCount] = nullptr;
		cout << "Xoa bai do thanh cong!\n";
		return true;
	}
	bool AddVehicle(){
		if(currentLotCount==0){ cout<<"Chua co bai do xe\n"; return false; }
		int vID,entryTime,parkingDuration,typeChoice;
		cout<<"Nhap ma xe:"; cin>>vID;
		for(int i=0;i<currentLotCount;i++){
			if(parkingLots[i] != nullptr && parkingLots[i]->findVehicle(vID)!=-1){
				cout<<"Ma xe da ton tai!\n";
				return false;
			}
		}
		cout<<"Chon loai xe (1.Car, 2.Motorcycle, 3.Bicycle):"; cin>>typeChoice;
		cout<<"Nhap thoi gian vao bai:"; cin>>entryTime;
		cout<<"Nhap thoi gian do xe:"; cin>>parkingDuration;
		if(entryTime<0 || entryTime>23 || parkingDuration<1 || parkingDuration>23){
			cout<<"Thoi gian khong hop le!\n";
			return false;
		}
		Vehicle* v = nullptr;
		if(typeChoice==1){
			int seats; cout<<"Nhap so cho ngoi:"; cin>>seats;
			v = new Car(vID, entryTime, parkingDuration, seats);
		}else if(typeChoice==2){
			int cc; cout<<"Nhap dung tich cc:"; cin>>cc;
			v = new Motorcycle(vID, entryTime, parkingDuration, cc);
		}else if(typeChoice==3){
			int elec; cout<<"Xe dap dien? (1:Co, 0:Khong):"; cin>>elec;
			v = new Bicycle(vID, entryTime, parkingDuration, elec!=0);
		}else{
			cout<<"Loai xe khong hop le!\n";
			return false;
		}
		for(int i=0;i<currentLotCount;i++){
			if(parkingLots[i] != nullptr && !parkingLots[i]->isFull()){
				parkingLots[i]->addVehicle(v);
				cout<<"Them xe thanh cong! Ma bai do:"<<parkingLots[i]->getParkID()<<endl;
				return true;
			}
		}
		delete v;
		cout<<"Tat ca bai do da day!\n";
		return false;
	}
	bool RemoveVehicle(int vID){
		for(int i=0;i<currentLotCount;i++){
			if(parkingLots[i] != nullptr && parkingLots[i]->removeVehicle(vID)){
				cout<<"Lay xe ra thanh cong!\n";
				return true;
			}
		}
		cout<<"Khong tim thay xe!\n";
		return false;
	}
	void listVehicletype(string type){
		for(int i=0;i<currentLotCount;i++){
			if(parkingLots[i] != nullptr) parkingLots[i]->listVehicleType(type);
		}
	}
	void informationVehicle(int parkID){
		for(int i=0;i<currentLotCount;i++){
			if(parkingLots[i] != nullptr && parkingLots[i]->getParkID()==parkID){
				parkingLots[i]->InformationVehicle();
				return;
			}
		}
	}
	void DisplayLotInfor(){
		for(int i=0;i<currentLotCount;i++){
			if(parkingLots[i] != nullptr){
				parkingLots[i]->displayLotInfor();
				parkingLots[i]->InformationVehicle();
			}
		}
	}
	void AverageFee(){
		for(int i=0;i<currentLotCount;i++){
			if(parkingLots[i] != nullptr){
				cout<<"Bai xe:"<<parkingLots[i]->getParkID()<<endl;
				parkingLots[i]->averageFee();
			}
		}
	}
	void runMenu();
};

void SystemInterface::runMenu(){
	int chon;
	while(true){
		cout<<"\n=====Quan ly bai do xe====\n";
		cout<<"1.Tao bai do\n2.Them xe\n3.Xoa bai do\n4.Lay xe ra\n5.Hien thi tat ca bai do\n6.Hien thi xe theo bai\n7.Liet ke xe theo loai\n8.Bao cao phi trung binh\n9.Thoat\nChon:";
		cin>>chon;
		if(chon==1) 
			addLot();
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
			int vID; cout<<"Nhap ma xe:"; 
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
			cout<<"Thoat chuong trinh\n"; 
			break; 
		}
		else cout<<"Lua chon khong hop le!";
	}
}

int main(){
	SystemInterface s;
	s.runMenu();
	return 0;
}
