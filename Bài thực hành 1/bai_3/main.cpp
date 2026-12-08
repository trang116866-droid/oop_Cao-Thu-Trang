#include<bits/stdc++.h>
using namespace std;
class Vehicle{
	private: 
		int vehicleID;
		std::string vehicleType;
		int entryTime;
		int parkingDuration;
		double parkingFee;
		bool isOccupied; 
	public:
		Vehicle(){
			vehicleID=0;
			vehicleType="";
			parkingDuration=0; 
			entryTime=0;
			parkingFee=0;
			isOccupied= false; 
		}
		Vehicle(int ID,string Type,int Time,int Duration ){
			vehicleID=ID;
			vehicleType=Type;
			entryTime=Time;
			parkingDuration=Duration;
		}
		string getVehicleType(){
			return vehicleType;
		}
		int getVehicleID() const{
			return vehicleID;
		}
		void setvehicleID(int ID){
			if(ID<0){
				cout<<"Ma dinh danh khong hop le"; 
			}
		}
		void setvehicleType(string Type){
    		bool valid = (Type == "Car" || Type == "Motorcycle" || Type == "Bicycle" || Type == "car" || Type == "motorcycle" || Type == "bicycle");
    		for (int i = 0; i < (int)Type.length(); i++) {
        		if (isdigit(Type[i])) {
            		cout << "Du lieu vao khong hop le\n";
            		return;
        		}
    		}
    		if (!valid) {
        		cout << "Loai xe khong hop le!\n";
        		return;
    		}
    		vehicleType = Type;
		}
		void setentryTime(int Time){
			if(Time<0 && Time >23)
				cout<<"Gio vao bai khong hop le";
			else{
				entryTime=Time;
			} 
		}
		void setparkingDuration(int Duration){
			if(Duration<1 || Duration >23){
				cout<<"Gio do khong hop le"; 
			} 
			else {
				parkingDuration=Duration;
			}
		}
		void setparkingFee(double Fee){
			if(Fee<0){
				cout<<"Phi do xe khong hop le";
			} 
		}
		double calculateFee(){
			if(vehicleType=="Car"||vehicleType=="car"){
				if((entryTime>=6 && entryTime<10) ||(entryTime>=15 && entryTime<19)){
					if(parkingDuration>0 && parkingDuration<=2){
						parkingFee=(6+0.3*6)*parkingDuration;
					}
					else{
						parkingDuration-=2;
						parkingFee=(6+0.3*6)*2+((6+0.3*6)-(6+6*0.3)*0.1)*parkingDuration;
					}
				}
				else{
					if(parkingDuration>0 && parkingDuration<=2){
						parkingFee=(6-0.05*6)*parkingDuration;
					}
					else{
						parkingDuration-=2;
						parkingFee=(6-0.05*6)*2+((6-0.05*6)-(6-0.05*6)*0.1)*parkingDuration;
					}
				}
			}
			else if(vehicleType=="Motorcycle"||vehicleType=="motorcycle"){
				if((entryTime>=6 && entryTime<10) ||(entryTime>=15 && entryTime<19)){
					if(parkingDuration>0 && parkingDuration<=2){
						parkingFee=(4+0.3*4)*parkingDuration;
					}
					else{
						parkingDuration-=2;
						parkingFee=(4+0.3*4)*2+((4+0.3*4)-(4+4*0.3)*0.1)*parkingDuration;
					}
				}
				else{
					if(parkingDuration>0 && parkingDuration<=2){
						parkingFee=(4-0.05*4)*parkingDuration;
					}
					else{
						parkingDuration-=2;
						parkingFee=(4-0.05*4)*2+((4-0.05*4)-(4-0.05*4)*0.1)*parkingDuration;
					}
				}
			}
			else{
				if((entryTime>=6 && entryTime<10) ||(entryTime>=15 && entryTime<19)){
					if(parkingDuration>0 && parkingDuration<=2){
						parkingFee=(2+0.3*2)*parkingDuration;
					}
					else{
						parkingDuration-=2;
						parkingFee=(2+0.3*2)*2+((2+0.3*2)-(2+2*0.3)*0.1)*parkingDuration;
					}
				}
				else{
					if(parkingDuration>0 && parkingDuration<=2){
						parkingFee=(2-0.05*2)*parkingDuration;
					}
					else{
						parkingDuration-=2;
						parkingFee=(2-0.05*2)*2+((2-0.05*2)-(2-0.05*2)*0.1)*parkingDuration;
					}
				}
			}
			return parkingFee;
		}
		void display(){
			cout<<vehicleID<<endl<<vehicleType<<endl<<entryTime<<endl<<parkingDuration<<endl<<parkingFee<<endl;
		} 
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
			currentVehicleCount=0;
		}
		ParkingLot(int pID,char pSize){
				parkID=pID;
				size=pSize;
				currentVehicleCount=0;
				if(size=='S' || size=='s')
					capacity=1;
				else if(size=='M' || size=='m')
					capacity=2;
				else if(size=='L' || size=='l')
					capacity==3;
				else capacity=1;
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
    	for (int i = 0; i < capacity; i++) 
			vehicles[i] = nullptr;
    	for (int i = 0; i < currentVehicleCount; i++) {
        	if (other.vehicles[i] != nullptr)
            	vehicles[i] = new Vehicle(*other.vehicles[i]);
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
    	for (int i = 0; i < capacity; i++) 
			vehicles[i] = nullptr;
    	for (int i = 0; i < currentVehicleCount; i++) {
        	if (other.vehicles[i] != nullptr)
            	vehicles[i] = new Vehicle(*other.vehicles[i]);
    	}
    	return *this;
	}
		int getParkID(){
			return parkID;
		}
		char getSize(){
			return size;
		}
		bool isFull() const{
			if(size=='S' || size=='s')
				return currentVehicleCount>=1;
			if(size=='M' || size=='m')
				return currentVehicleCount>=2;
			if(size=='L' || size=='l')
				return currentVehicleCount>=3;
			return true;
		}
		void resize(int newCapacity){
    	Vehicle** newArr = new Vehicle*[newCapacity];
    	for (int i = 0; i < newCapacity; i++) 
			newArr[i] = nullptr;
    	for (int i = 0; i < currentVehicleCount; i++) {
        	newArr[i] = vehicles[i];
    	}
    	delete[] vehicles;
    	vehicles = newArr;
    	capacity = newCapacity;
	}
		bool addVehicle(const Vehicle& v){
			if (currentVehicleCount == capacity) {
        		resize(capacity * 2);
    		}
    		vehicles[currentVehicleCount] = new Vehicle(v);
    		currentVehicleCount++;
    		return true;
		}
		int findVehicle(int vID) const{
			for(int i=0;i<currentVehicleCount;i++){
				if(vehicles[i]->getVehicleID()==vID && vehicles[i]!=nullptr){
					return i;
				}
			}
			return -1;
		}
		bool removeVehicle(int vID){
			int k=findVehicle(vID);
			if(k==-1){
				return false;
			}
			for(int i=k;i<currentVehicleCount-1;i++){
				vehicles[i]=vehicles[i+1];
			}
			currentVehicleCount--;
			vehicles[currentVehicleCount]=nullptr;
			return true;
		}
		void displayLotInfor(){
			cout<<parkID<<" "<<size<<" "<<currentVehicleCount;
		}
		void InformationVehicle(){
			for(int i=0;i<currentVehicleCount;i++){
				if(vehicles[i]!=nullptr)
					vehicles[i]->display();
			}
		}
		void listVehicleType(string type){
			bool timkiem=false;
			for(int i=0;i<currentVehicleCount;i++){
				if(vehicles[i]->getVehicleType()==type && vehicles[i]!=nullptr){
					vehicles[i]->display();
					timkiem=true;
				}
			}
			if(timkiem==false){
				cout<<"Khong tim thay xe"<<endl;
			}
		}
		void averageFee(){
			double phitbCar=0;
			double phitbBicycle=0;
			double phitbMotorcycle=0;
			int c=0;
			int m=0;
			int b=0;
			for(int i=0;i<currentVehicleCount;i++){
				if((vehicles[i]->getVehicleType()=="Car" || vehicles[i]->getVehicleType()=="car") && vehicles[i]!=nullptr){
					phitbCar+=vehicles[i]->calculateFee();
					c++;
				}
				if((vehicles[i]->getVehicleType()=="Bicycle" || vehicles[i]->getVehicleType()=="bicycle") && vehicles[i]!=nullptr){
					phitbBicycle+=vehicles[i]->calculateFee();
					b++;
				}
				if((vehicles[i]->getVehicleType()=="Motorcycle" || vehicles[i]->getVehicleType()=="motorcycle") && vehicles[i]!=nullptr){
					phitbMotorcycle+=vehicles[i]->calculateFee();
					m++;
				}
			}
			if(c>0)
				cout<<"Phi trung binh xe Car:"<<phitbCar/c<<endl;
			else
				cout<<"Khong co xe Car"<<endl;
			if(b>0)
				cout<<"Phi trung binh xe Bicycle:"<<phitbBicycle/b<<endl;
			else
				cout<<"Khong co xe Bicycle"<<endl;
			if(m>0)
				cout<<"Phi trung binh xe Motorcycle:"<<phitbMotorcycle/m<<endl;
			else 
				cout<<"Khong co xe Motorcycle"<<endl;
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
			for(int i=0;i,lotCapacity;i++){
				parkingLots[i]=nullptr;
			}
		}
		~SystemInterface() {
        clearLots();
    }

    	SystemInterface(const SystemInterface& other) {
        	lotCapacity = other.lotCapacity;
        	currentLotCount = other.currentLotCount;
        	parkingLots = new ParkingLot*[lotCapacity];
        	for (int i = 0; i < lotCapacity; i++) {
            	parkingLots[i] = nullptr;
        	}
        	for (int i = 0; i < currentLotCount; i++) {
            	if (other.parkingLots[i] != nullptr) {
                parkingLots[i] = new ParkingLot(*other.parkingLots[i]);
            	}
        	}
    	}

    	SystemInterface& operator=(const SystemInterface& other) {
        	if (this == &other) return *this;
        	clearLots();
        	lotCapacity = other.lotCapacity;
        	currentLotCount = other.currentLotCount;
        	parkingLots = new ParkingLot*[lotCapacity];
        	for (int i = 0; i < lotCapacity; i++) {
            	parkingLots[i] = nullptr;
        	}
        	for (int i = 0; i < currentLotCount; i++) {
            	if (other.parkingLots[i] != nullptr) {
                	parkingLots[i] = new ParkingLot(*other.parkingLots[i]);
            	}
        	}
        	return *this;
    	}
    	void resizeSystem(int newCapacity) {
        	if (newCapacity <= lotCapacity) return;
        	ParkingLot** newLots = new ParkingLot*[newCapacity];
        	for (int i = 0; i < newCapacity; i++) {
            	newLots[i] = nullptr;
        	}
        	for (int i = 0; i < currentLotCount; i++) {
            	newLots[i] = parkingLots[i];
        	}
        	delete[] parkingLots;
        	parkingLots = newLots;
        	lotCapacity = newCapacity;
    	}

    	bool addLot() {
        	if (currentLotCount == lotCapacity) {
            	resizeSystem(lotCapacity * 2);
        	}
        	int pID;
        	char pSize; // S?a t? int thành char
        	cout << "Nhap ma bai do: ";
        	cin >> pID;
        	cout << "Nhap kich thuoc bai do (S/M/L): ";
        	cin >> pSize;
        	parkingLots[currentLotCount] = new ParkingLot(pID, pSize);
        	currentLotCount++;
        	return true;
    	}
    	bool removeLot(int pID) {
        	int k = -1;
        	for (int i = 0; i < currentLotCount; i++) {
            	if (parkingLots[i] != nullptr && parkingLots[i]->getParkID() == pID) {
                	k = i;
                	break;
            	}
        	}
        	if (k == -1) {
            	cout << "Khong tim thay bai do!\n";
            	return false;
        	}

        	delete parkingLots[k];
        	for (int i = k; i < currentLotCount - 1; i++) {
            	parkingLots[i] = parkingLots[i + 1];
        	}
        	currentLotCount--;
        	parkingLots[currentLotCount] = nullptr;
        	cout << "Xoa bai do thanh cong!\n";
        	return true;
    	}
		bool AddVehicle(){
			if(currentLotCount==0){
				cout<<"Chua co bai do xe";
				return false;
			}
			int vID,entryTime,parkingDuration;
			string vehicleType;
			cout<<"Nhap ma xe:";
			cin>>vID;
			for(int i=0;i<currentLotCount-1;i++){
				if(parkingLots[i]->findVehicle(vID)!=-1 && parkingLots[i] != nullptr){
					cout<<"Ma xe da ton tai!";
					return false;
				}
			}
			cout<<"Nhap loai xe:";
			cin>>vehicleType;
			cout<<"Nhap thoi gian vao bai:";
			cin>>entryTime;
			cout<<"Nhap thoi gian do xe:";
			cin>>parkingDuration;
			Vehicle v;
			v.setvehicleID(vID);
			v.setvehicleType(vehicleType);
			v.setentryTime(entryTime);
			v.setparkingDuration(parkingDuration);
			for(int i=0;i<currentLotCount-1;i++){
				if(parkingLots[i]->addVehicle(v) && parkingLots[i] != nullptr){
					cout<<"Them xe thanh cong!";
					cout<<"\nMa bai do:"<<parkingLots[i]->getParkID();
					return true;
				}
			}
			cout<<"Tat ca bai do da day!";
			return false;
		}
		bool RemoveVehicle(int vID){
			for(int i=0;i<currentLotCount-1;i++){
				if(parkingLots[i]->findVehicle(vID)!=-1 && parkingLots[i] != nullptr){
					parkingLots[i]->removeVehicle(vID);
					cout<<"Lay xe ra thanh cong!";
					return true;
				}
			}
			cout<<"Khong tim thay xe!";
			return false;
		}
		void listVehicletype(string type){
			for(int i=0;i<currentLotCount-1;i++){
				if(parkingLots[i] != nullptr)
					parkingLots[i]->listVehicleType(type);
			}
		}
		void informationVehicle(int parkID){
			for(int i=0;i<currentLotCount-1;i++){
				if(parkingLots[i]->getParkID()==parkID && parkingLots[i] != nullptr){
					parkingLots[i]->InformationVehicle();
					return;
				}
			}
		}
		void DisplayLotInfor(){
			for(int i=0;i<currentLotCount-1;i++){
				if(parkingLots[i] != nullptr)
					parkingLots[i]->displayLotInfor();
			}
		}
		void AverageFee(){
			for(int i=0;i<currentLotCount-1;i++){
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
		cout<<"1.Tao bai do\n";
		cout<<"2.Them xe\n";
		cout<<"3.Xo bai do\n";
		cout<<"4.Lay xe ra\n";
		cout<<"5.Hien thi tat ca bai do\n";
		cout<<"6.Hien thi xe theo bai\n";
		cout<<"7.Liet ke xe theo loai\n";
		cout<<"8.Bao cao phi trung binh\n";
		cout<<"9.Thoat\n";
		cout<<"Chon:";
		cin>>chon;
		if(chon==1){
			addLot();
		}
		else if(chon==2){
			AddVehicle();
		}
		else if(chon==3){
			int pID;
			cout<<"Nhap ma so bai do can xoa:";
			cin>>pID;
			removeLot(pID);
		}
		else if(chon==4){
			int vID;
			cout<<"Nhap ma xe:";
			cin>>vID;
			RemoveVehicle(vID);
		}
		else if(chon==5){
			DisplayLotInfor();
		}
		else if(chon==6){
			int parkID;
			cout<<"Nhap ma bai do:";
			cin>>parkID;
			informationVehicle(parkID);
		}
		else if(chon==7){
			string type;
			cout<<"Nhap loai xe(Motorcycle/Car/Bicycle):";
			cin>>type;
			listVehicletype(type);
		}
		else if(chon==8){
			AverageFee();
		}
		else if(chon==9){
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
