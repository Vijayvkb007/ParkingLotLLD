# Parking Lot System

### Functional Requirements

1. Parking lot should have multiple spots of different size
2. Supports 3 types of Vehi, (Car, Bike, Truck)
3. Customer can park based on size
4. Ticket calculation based on size and time and peak hours

### Non-Functional Requirements

1. Must scale to large number of spots
2. Reliable tracking system for spot and due collection

## Classes required

1. Vehicle (Interface) :
   has a license plate (str), Size (Vsize)

   Bike, Car, Truck

2. VehicleSize (Enum):

   SMALL, MEDIUM, LARGE

3. ParkingSpot (Interface):
   has bool isAvail(), void occupy(V), void vacate(), int getSpotNo(), VehicleSize getSize()

   Compact, Regular, Oversized
   each has spot no and vehicle instance

4. ParkingManager (Class):
   Map<VehicleSize, List<ParkingSpots>>
   Map<Vehicle, ParkingSpots>
   ParkingSpot findSpot(), parkVehicle(V), unpark(V)

5. Ticket (Class):
   str id, Vehicle V, ParkingSpot P, time entry, exit
   & calculate fee

6. FareStrategy & FareCalculator

   FareCalculator(C) <- FareStartegy(I) <- (BaseStra(C), PeakStrat(C))  
   BaseFareStrategy : size(multiplier) and time
   PeakHourStrategy : time of the day(cost for peaktime)

7. ParkingLot(C)

   ParkingManager PM
   FareCalculator FC
   Ticket enterVehicle(Vehicle) (relates to PM)
   void leaveVehicle(Ticket) (relate to FC)
