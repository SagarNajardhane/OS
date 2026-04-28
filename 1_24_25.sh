clear 
while [ 1 ] 
do  
echo -ne "1. Create 2.Display 3.Insert 4.Search 5.Modify 6.Delete 7.Exit\n" 
echo  -e "Enter the Choice=\c" 
read ch 
case $ch in  
1)  
echo -n "Enter the file name: " 
read fname 
if [ -e $fname ]  
then 
echo "File Already Exist" 
else 
>> $fname 
echo "File created succesfully" 
fi 
;; 
2) 
echo -n "Enter the file name" 
read fname 
if [ -e $fname ] 
then 
echo "Content of $fname " 
sort -n $fname 
#cat #$fname 
else 
echo "File not found" 
fi 
;; 
3) 
echo -n "Enter the file name " 
read fname 
if [ -e $fname ] 
then 
echo "Enter the roll number " 
read roll 
grep -w "$roll" $fname 
ans=$? 
if [ $ans -eq 0 ] 
then 
echo "Record Already exists" 
else 
echo -n "Enter the name of the student: " 
read name 
echo $roll $name >> $fname 
echo "Student added successfully" 
fi 
else 
echo "File Not Exists" 
fi 
;; 
4) 
echo -n "Enter the file name " 
read fname 
if [ -e $fname ] 
 then 
 echo -n "Enter the roll number of student:  " 
 read roll 
 grep -w "$roll" $fname 
 ans=$? 
 if [ $ans -eq 0 ]  
  then 
  echo "Record found" 
 else 
  echo "Record not found" 
 fi 
else 
 echo "File not exist" 
fi 
;; 
5) 
 echo -n "Enter the file name "  
 read fname 
 if [ -e $fname  ]  
 then 
  echo -n "Enter the roll number: " 
  read roll 
  grep -w "$roll"  $fname 
  ans=$? 
  if [ $ans -eq 0  ]  
  then  
   echo -n "Enter New roll and new name: " 
   read nroll nname 
   grep -w "$nroll" $fname 
   ans=$? 
   if [ $ans -eq 0 ]  
   then 
    echo Record already present please try another roll no 
   else 
    grep -v "$roll" $fname >> temp 
    echo "$nroll" $nname >> temp 
    rm $fname 
    cp temp $fname 
    rm temp 
    echo "Record successfully Modified" 
   fi 
  else 
   echo "Record Not Present" 
  fi 
 else 
  echo "File Not Exists" 
 fi 
;; 
6) 
echo -n "Enter the file name: " 
read fname 
if [ -e $fname ]  
then 
 echo -n "Enter the Roll Number: " 
 read roll 
 grep -w "$roll" $fname 
 ans=$? 
 if [ $ans -eq 0 ]  
 then 
  grep -v "$roll" $fname >> temp 
  rm $fname 
  cp temp $fname 
  rm temp 
  echo "Record Successfully Deleted" 
 else 
  echo "Record does not found  " 
 fi 
else 
 echo "File not Exists" 
fi 
;; 
7) exit 
;; 
 
*)  
echo "invalid choice" ;;  
 
esac  
done 