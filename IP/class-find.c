
#include<stdio.h>

int main()
{
    int a,b,c,d;
    int networkbits,hostbits;
    char *class;

    printf("Enter IP Address: ");
    scanf("%d.%d.%d.%d",&a,&b,&c,&d);

    // Find Class
    if(a>=1 && a<=126)
    {
        class="A";
        networkbits=8;
        hostbits=24;
    }
    else if(a>=128 && a<=191)
    {
        class="B";
        networkbits=16;
        hostbits=16;
    }
    else if(a>=192 && a<=223)
    {
        class="C";
        networkbits=24;
        hostbits=8;
    }
    else if(a>=224 && a<=239)
    {
        class="D";
        networkbits=0;
        hostbits=0;
    }
    else if(a>=240 && a<=255)
    {
        class="E";
        networkbits=0;
        hostbits=0;
    }
    else
    {
        printf("Invalid IP Address");
        return 0;
    }

    // Find Type
    if(a==10 || a==127 ||
       (a==172 && b>=16 && b<=31) ||
       (a==192 && b==168))
    {
        printf("Type: Private / Special\n");
    }
    else
    {
        printf("Type: Public / Other\n");
    }

    // Display Results
    printf("Class: %s\n",class);

    if(networkbits!=0)
    {
        printf("Network Bits: %d\n",networkbits);
        printf("Host Bits: %d\n",hostbits);

        printf("Default Subnet Mask: ");

        if(networkbits==8)
            printf("255.0.0.0\n");
        else if(networkbits==16)
            printf("255.255.0.0\n");
        else if(networkbits==24)
            printf("255.255.255.0\n");
    }
    else
    {
        printf("Default Subnet Mask: Not Applicable\n");
        printf("Network Bits: Not Applicable\n");
        printf("Host Bits: Not Applicable\n");
    }

    return 0;
}
