import re
import os
import sys
filename="Uefi_"+os.environ["TARGETID"]+"_"+os.environ["VAR"]+"_Mapit"+".txt"
filepath=os.path.join(sys.argv[1], filename)

f1=open(filepath,'w')
m="File_Name"

f1.write(m.rjust(33))
f1.write("\t\t\tText\t\t\t  " +"BSS\t\t" + "\tRO Data\t\t\t" + "RW Data\t\t\t"+ "Grand Total")
f1.write("\n")
f1.write("--------------------------------------------------------------------------------------------------------------------------\n")
f1.close()
a=b=c=d=e=0
for roots,dirs,files in os.walk(sys.argv[1]):
 for dir in dirs:
  if (dir == "Core"):
   for root,dirs2,files1 in os.walk(os.path.join(roots,dir)):
    for file in files1:
        if file.endswith('.map.txt'):
            f=open(filepath,'a+')
            f2=open(os.path.join(root,file),'r')
            lines=f2.readlines()
            for line in lines:
                if 'Text          :' in line:
                  num=(re.search(r'\d+', line).group(0))
                  l1=file.split()
                  l2=num.split()
                  f.write(l1[0].rjust(33)+":")
                  f.write("\t\t\t")
                  f.write(l2[0].rjust(0))
                  a=a+int(num)
                elif 'BSS' in line:
                  num=(re.search(r'\d+', line).group(0))
                  l2=num.split()
                  f.write('\t\t'+ l2[0].rjust(10))
                  b=b+int(num)
                elif 'RO Data' in line:
                  num=(re.search(r'\d+', line).group(0))
                  l2=num.split()
                  f.write('\t\t'+ l2[0].rjust(10))
                  c=c+int(num)
                elif 'RW Data' in line:
                  num=(re.search(r'\d+', line).group(0))
                  l2=num.split()
                  f.write('\t\t'+ l2[0].rjust(10))
                  d=d+int(num)
                elif 'Grand Total   :' in line:
                  num=(re.search(r'\d+', line).group(0))
                  l2=num.split()
                  f.write('\t\t'+ l2[0].rjust(10))
                  e=e+int(num)
                    
                 				  
            f.write('\n\n')
   m="Total:"
   f.write("--------------------------------------------------------------------------------------------------------------------\n")
   f.write(m.rjust(33))
   f.write(' \t\t\t%d \t\t%d\t\t\t%d\t\t\t%d\t\t\t%d' %(a,b,c,d,e))
   f.close()
   sys.exit(0)