program matrix
  implicit none
  integer :: i,j,k,n
  integer, allocatable :: a(:,:), b(:,:), c(:,:)
  character(len=32) :: arg
  n=160
  if (command_argument_count()>0) then
     call get_command_argument(1,arg)
     read(arg,*) n
  end if
  allocate(a(n,n),b(n,n),c(n,n))
  c=0
  do i=1,n
     do j=1,n
        a(j,i)=mod((i-1)*n+j-1,7)
        b(j,i)=mod((i-1)*n+j-1,5)
     end do
  end do
  do i=1,n
     do k=1,n
        do j=1,n
           c(j,i)=c(j,i)+a(k,i)*b(j,k)
        end do
     end do
  end do
  print '(i0)',sum(c)
end program
