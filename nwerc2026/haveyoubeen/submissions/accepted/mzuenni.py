s=input()
print(len(s)-sum(s.count(x)for x in["NW","WE","ER","RC"]))
