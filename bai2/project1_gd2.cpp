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
			if((Type!="Car" && Type!="Motocycle" && Type!="Bicycle") || (Type!="car"&& Type!="motorcycle"&& Type!="bicycle")){
				cout<<"Loai xe khong hop le!"; 
			}
			else{
				for(int i=0;i<Type.length();i++){
					if(isdigit(Type[i])){
						cout<<"Du lieu vao khong hop le";
						break; 
					} 
				} 
			} 
		}
		void setentryTime(int Time){
			if(Time<0 && Time >23)
				cout<<"Gio vao bai khong hop le"; 
		}
		void setparkingDuration(int Duration){
			if(Duration<1 && Duration >23){
				cout<<"Gio do khong hop le"; 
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
	static const int MAX_VEHICLES=3;
	Vehicle vehicles[MAX_VEHICLES];
	int currentVehicleCount;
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
		bool addVehicle(const Vehicle& v){
			if(isFull()){
				cout<<"Bai do xe da day,khong the chua them";
				return false;
			}
			vehicles[currentVehicleCount]=v;
			currentVehicleCount++;
			return true;
		}
		int findVehicle(int vID) const{
			for(int i=0;i<currentVehicleCount;i++){
				if(vehicles[i].getVehicleID()==vID){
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
			return true;
		}
		void displayLotInfor(){
			cout<<parkID<<" "<<size<<" "<<currentVehicleCount;
		}
		void InformationVehicle(){
			for(int i=0;i<currentVehicleCount;i++){
				vehicles[i].display();
			}
		}
		void listVehicleType(string type){
			bool timkiem=false;
			for(int i=0;i<currentVehicleCount;i++){
				if(vehicles[i].getVehicleType()==type){
					vehicles[i].display();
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
				if(vehicles[i].getVehicleType()=="Car" || vehicles[i].getVehicleType()=="car"){
					phitbCar+=vehicles[i].calculateFee();
					c++;
				}
				if(vehicles[i].getVehicleType()=="Bicycle" || vehicles[i].getVehicleType()=="bicycle"){
					phitbBicycle+=vehicles[i].calculateFee();
					b++;
				}
				if(vehicles[i].getVehicleType()=="Motorcycle" || vehicles[i].getVehicleType()=="motorcycle"){
					phitbMotorcycle+=vehicles[i].calculateFee();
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
		static const int MAX_LOTS=10;
		ParkingLot parkingLots[MAX_LOTS];
		int currentLotCount;
	public:
		SystemInterface(){
			currentLotCount=0;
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
			for(int i=0;i<currentLotCount;i++){
				if(parkingLots[i].findVehicle(vID)!=-1){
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
			for(int i=0;i<currentLotCount;i++){
				if(parkingLots[i].addVehicle(v)){
					cout<<"Them xe thanh cong!";
					cout<<"\nMa bai do:"<<parkingLots[i].getParkID();
					return true;
				}
			}
			cout<<"Tat ca bai do da day!";
			return false;
		}
		bool addLot(){
			if(currentLotCount>=MAX_LOTS){
				cout<<"Bai do xe da day";
				return false;
			}
			int pID;
			int pSize;
			cout<<"Nhap ma bai do:";
			cin>>pID;
			cout<<"Nhap kih thuoc bai do(S/M/L):";
			cin>>pSize;
			parkingLots[currentLotCount]=ParkingLot(pID,pSize);
			currentLotCount++;
			return true;
		}
		bool removeLot(int pID){
			int k=-1;
			for(int i=0;i<currentLotCount;i++){
				if(parkingLots[i].getParkID()==pID){
					k=i;
					break;
				}
			}
			if(k==-1){
				return false;
			}
			for(int i=k;i<currentLotCount-1;i++){
				parkingLots[i]=parkingLots[i+1];
			}
			currentLotCount--;
			return true;
		}
		bool RemoveVehicle(int vID){
			for(int i=0;i<currentLotCount;i++){
				if(parkingLots[i].findVehicle(vID)!=-1){
					parkingLots[i].removeVehicle(vID);
					cout<<"Lay xe ra thanh cong!";
					return true;
				}
			}
			cout<<"Khong tim thay xe!";
			return false;
		}
		void listVehicletype(string type){
			for(int i=0;i<currentLotCount;i++){
				parkingLots[i].listVehicleType(type);
			}
		}
		void informationVehicle(int parkID){
			for(int i=0;i<currentLotCount;i++){
				if(parkingLots[i].getParkID()==parkID){
					parkingLots[i].InformationVehicle();
					return;
				}
			}
		}
		void DisplayLotInfor(){
			for(int i=0;i<currentLotCount;i++){
				parkingLots[i].displayLotInfor();
			}
		}
		void AverageFee(){
			for(int i=0;i<currentLotCount;i++){
				cout<<"Bai xe:"<<parkingLots[i].getParkID()<<endl;
				parkingLots[i].averageFee();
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
